#!/usr/bin/env python3
"""Losslessly repack only the PNG IDAT streams in a generated art_data.hpp."""
import argparse
import concurrent.futures
import ctypes
import ctypes.util
import os
from pathlib import Path
import re
import struct
import tempfile
import zlib

SIGNATURE = b"\x89PNG\r\n\x1a\n"
ARRAY = re.compile(r"static const unsigned char ART_(\d+)\[(\d+)\] = \{\n([\d,\n]+)\n\};")
BLOB = re.compile(r'(\{"[^"\n]+", ART_(\d+), )(\d+)(, [^\n]*?\},)')


def read_art_header(path):
    """art_data.hpp may include art_data_N.hpp parts (GitHub file size limit): inline them."""
    text = path.read_text(encoding="ascii")
    def part(m):
        body = (path.parent / m.group(1)).read_text(encoding="ascii")
        return body.split("#pragma once\n\n", 1)[-1]
    return re.sub(r'#include "(art_data_\d+\.hpp)"\n', part, text)


def chunks(png):
    at = len(SIGNATURE)
    while at + 12 <= len(png):
        n = struct.unpack_from(">I", png, at)[0]
        end = at + n + 12
        if end > len(png):
            raise ValueError("truncated PNG")
        key, data = png[at + 4:at + 8], png[at + 8:end - 4]
        if struct.unpack_from(">I", png, end - 4)[0] != zlib.crc32(key + data):
            raise ValueError("PNG CRC mismatch")
        yield key, data, png[at:end]
        at = end
        if key == b"IEND":
            if at != len(png):
                raise ValueError("unexpected data after IEND")
            return
    raise ValueError("missing IEND")


def pack_chunk(key, data):
    return (struct.pack(">I", len(data)) + key + data
            + struct.pack(">I", zlib.crc32(key + data)))


class ZopfliOptions(ctypes.Structure):
    _fields_ = [(name, ctypes.c_int) for name in
                ("verbose", "verbose_more", "numiterations", "blocksplitting",
                 "blocksplittinglast", "blocksplittingmax")]


class Zopfli:
    """Optional upstream libzopfli C library; routine is called in zlib mode."""
    def __init__(self, iterations):
        name = ctypes.util.find_library("zopfli")
        if not name:
            raise RuntimeError("--zopfli requires the optional libzopfli shared library")
        self.lib = ctypes.CDLL(name)
        self.opts = ZopfliOptions()
        self.lib.ZopfliInitOptions.argtypes = [ctypes.POINTER(ZopfliOptions)]
        self.lib.ZopfliInitOptions.restype = None
        self.lib.ZopfliInitOptions(ctypes.byref(self.opts))
        self.opts.numiterations = iterations
        self.lib.ZopfliCompress.argtypes = [
            ctypes.POINTER(ZopfliOptions), ctypes.c_int, ctypes.c_char_p,
            ctypes.c_size_t, ctypes.POINTER(ctypes.c_void_p), ctypes.POINTER(ctypes.c_size_t)]
        self.lib.ZopfliCompress.restype = None
        c = ctypes.util.find_library("c")
        if not c:
            raise RuntimeError("Could not locate the allocator for libzopfli")
        self.free = ctypes.CDLL(c).free
        self.free.argtypes = [ctypes.c_void_p]
        self.free.restype = None

    def compress(self, data):
        p, n = ctypes.c_void_p(), ctypes.c_size_t()
        try:
            self.lib.ZopfliCompress(ctypes.byref(self.opts), 1, data, len(data),
                                    ctypes.byref(p), ctypes.byref(n))
            if not p or not n.value:
                raise RuntimeError("libzopfli failed to produce a PNG stream")
            return ctypes.string_at(p, n.value)
        finally:
            self.free(p)


def repack_png(src, zop=None, zopfli_limit=0):
    if not src.startswith(SIGNATURE):
        return src                            # JPEGs and everything else stay byte-identical
    old = list(chunks(src))
    parts = [payload for key, payload, raw in old if key == b"IDAT"]
    if not parts:
        raise ValueError("PNG missing IDAT")
    deflated = b"".join(parts)
    scanlines = zlib.decompress(deflated)
    best = deflated
    for strategy in (zlib.Z_DEFAULT_STRATEGY, zlib.Z_FILTERED, zlib.Z_RLE, zlib.Z_HUFFMAN_ONLY):
        c = zlib.compressobj(9, zlib.DEFLATED, 15, 9, strategy)
        trial = c.compress(scanlines) + c.flush()
        if len(trial) < len(best):
            best = trial
    if zop and (not zopfli_limit or len(scanlines) <= zopfli_limit):
        trial = zop.compress(scanlines)
        if len(trial) < len(best):
            best = trial
    if zlib.decompress(best) != scanlines:
        raise RuntimeError("refusing to write a changed PNG scanline")
    result = bytearray(SIGNATURE)
    have_idat = False
    for key, data, raw in old:
        if key != b"IDAT":
            result += raw
        elif not have_idat:
            result += pack_chunk(key, best)
            have_idat = True
    return bytes(result) if len(result) < len(src) else src


def process_art(args):
    if args.input.resolve() == args.output.resolve():
        raise ValueError("use a separate output header, then compare before replacing the original")
    src = read_art_header(args.input)
    art, sep, table = src.partition("\nstruct ArtBlob ")
    if not sep or re.search(r"ART_BLOB_COUNT = \d+;", table) is None:
        raise ValueError("not a header generated by tools/embed_art.cpp")
    arrays = list(ARRAY.finditer(art))
    blobs = list(BLOB.finditer(table))
    expected = int(re.search(r"ART_BLOB_COUNT = (\d+);", table)[1])
    ids = [int(m[1]) for m in arrays]
    if ids != list(range(expected)) or [int(m[2]) for m in blobs] != ids:
        raise ValueError("array and metadata IDs did not match the complete generated layout")
    if any(a[2] != b[3] for a, b in zip(arrays, blobs)):
        raise ValueError("array and metadata lengths disagree")
    zop = Zopfli(args.zopfli) if args.zopfli else None
    dest_sizes = []
    before = 0
    improved = 0

    def transform(a):
        original = bytes(int(n) for n in a[3].replace("\n", "").split(",") if n)
        if len(original) != int(a[2]):
            raise ValueError("wrong declared length for ART_" + a[1])
        return repack_png(original, zop, args.zopfli_limit)

    tmp_name = None
    try:
        with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", newline="\n",
                                         dir=args.output.parent, delete=False) as out:
            tmp_name = out.name
            at = 0
            with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
                for a, data in zip(arrays, pool.map(transform, arrays)):
                    before += int(a[2])
                    dest_sizes.append(len(data))
                    out.write(art[at:a.start()])
                    if len(data) == int(a[2]):
                        out.write(a[0])
                    else:
                        improved += 1
                        out.write(f"static const unsigned char ART_{a[1]}[{len(data)}] = {{\n")
                        for j in range(0, len(data), 40):
                            out.write(",".join(map(str, data[j:j + 40])) + ",\n")
                        out.write("};")
                    at = a.end()
            out.write(art[at:] + sep)
            out.write(BLOB.sub(lambda b: f"{b[1]}{dest_sizes[int(b[2])]}{b[4]}", table))
        os.replace(tmp_name, args.output)
    finally:
        if tmp_name and os.path.exists(tmp_name):
            os.unlink(tmp_name)
    after = sum(dest_sizes)
    print(f"{len(arrays)} resources, {improved} smaller PNGs, {before} -> {after} bytes "
          f"({before - after:+} bytes saved)")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("input", type=Path)
    p.add_argument("output", type=Path)
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--zopfli", type=int, default=0, metavar="ITERATIONS",
                   help="optional stronger compression through libzopfli (slower)")
    p.add_argument("--zopfli-limit", type=int, default=0, metavar="SCANLINE_BYTES",
                   help="skip Zopfli for larger decoded streams; 0 means no limit")
    args = p.parse_args()
    if args.jobs < 1 or args.zopfli < 0 or args.zopfli_limit < 0:
        p.error("expected --jobs > 0 and non-negative Zopfli settings")
    process_art(args)


if __name__ == "__main__":
    main()
