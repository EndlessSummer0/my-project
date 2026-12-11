#!/usr/bin/env python3
"""Package a smaller unsigned Windows release, retaining the original EXE."""
import argparse
import binascii
import ctypes
import ctypes.util
import os
from pathlib import Path
import struct
import subprocess
import tempfile
import zipfile


def pe_layout(data, offsets=None):
    if data[:2] != b'MZ':
        raise ValueError('not an MZ/PE executable')
    at = struct.unpack_from('<I', data, 0x3C)[0]
    if data[at:at + 4] != b'PE\0\0':
        raise ValueError('not a valid PE executable')
    machine, sections, _, symbols, symbols_count, opt_size, _ = struct.unpack_from(
        '<HHIIIHH', data, at + 4)
    opt = at + 24
    if machine != 0x8664 or struct.unpack_from('<H', data, opt)[0] != 0x20B:
        raise ValueError('expected an x86-64 PE32+ target')
    if opt_size < 112 + 16 * 8:
        raise ValueError('missing standard PE data directories')
    dirs = [struct.unpack_from('<II', data, opt + 112 + 8 * i) for i in range(16)]
    if dirs[4] != (0, 0):
        raise ValueError('signed executable: strip before signing, then package signed release unchanged')
    entry = struct.unpack_from('<I', data, opt + 16)[0]
    image = struct.unpack_from('<Q', data, opt + 24)[0]
    strings = symbols + 18 * symbols_count if symbols else None
    essential = {}
    for i in range(sections):
        p = opt + opt_size + i * 40
        raw_name = data[p:p + 8].split(b'\0', 1)[0]
        if raw_name.startswith(b'/') and strings is not None:
            offset = strings + int(raw_name[1:])
            raw_name = data[offset:data.index(b'\0', offset)]
        if raw_name.startswith((b'.debug', b'.zdebug', b'.stab')):
            continue
        size, rva, raw_size, offset = struct.unpack_from('<IIII', data, p + 8)
        flags = struct.unpack_from('<I', data, p + 36)[0]
        payload = data[offset:offset + raw_size] if offset else b''
        essential[raw_name] = (size, rva, flags, payload)
        if offsets is not None:
            offsets[raw_name] = p + 36
    # COFF symbols and debug data are allowed to change; retain all other directory RVAs.
    return machine, entry, image, dirs[:6] + dirs[7:], essential


def restore_bfd_flags(candidate, baseline):
    # Binutils may map these PE sections back as read-only. Preserve the
    # linker's exact write bit; no other change is allowed by pe_layout().
    flag_offsets = {}
    current = pe_layout(candidate, flag_offsets)
    result = bytearray(candidate)
    for name in (b'.idata', b'.CRT'):
        if name not in current[4] or name not in baseline[4]:
            continue
        old_flags, new_flags = baseline[4][name][2], current[4][name][2]
        if old_flags ^ new_flags == 0x80000000:
            struct.pack_into('<I', result, flag_offsets[name], old_flags)

    # Recalculate the PE checksum after restoring attributes. It has no
    # relationship to Authenticode (signed input is rejected upstream).
    checksum_at = struct.unpack_from('<I', result, 0x3C)[0] + 24 + 64
    struct.pack_into('<I', result, checksum_at, 0)
    words = result if len(result) % 2 == 0 else result + b'\0'
    checksum = sum(n for (n,) in struct.iter_unpack('<H', words))
    while checksum > 0xFFFF:
        checksum = (checksum & 0xFFFF) + (checksum >> 16)
    struct.pack_into('<I', result, checksum_at, checksum + len(result))
    return bytes(result)


def libdeflate(path, files):
    library = ctypes.util.find_library('deflate')
    if not library:
        raise RuntimeError('--libdeflate requires the optional libdeflate shared library')
    d = ctypes.CDLL(library)
    d.libdeflate_alloc_compressor.argtypes = [ctypes.c_int]
    d.libdeflate_alloc_compressor.restype = ctypes.c_void_p
    d.libdeflate_deflate_compress_bound.argtypes = [ctypes.c_void_p, ctypes.c_size_t]
    d.libdeflate_deflate_compress_bound.restype = ctypes.c_size_t
    d.libdeflate_deflate_compress.argtypes = [
        ctypes.c_void_p, ctypes.c_char_p, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_size_t]
    d.libdeflate_deflate_compress.restype = ctypes.c_size_t
    d.libdeflate_free_compressor.argtypes = [ctypes.c_void_p]
    d.libdeflate_free_compressor.restype = None
    compressor = d.libdeflate_alloc_compressor(12)
    if not compressor:
        raise RuntimeError('could not allocate libdeflate compressor')
    central = bytearray()
    try:
        with path.open('wb') as out:
            for name, data in files:
                name = name.encode('ascii')
                bound = d.libdeflate_deflate_compress_bound(compressor, len(data))
                buf = ctypes.create_string_buffer(bound)
                n = d.libdeflate_deflate_compress(compressor, data, len(data), buf, bound)
                if not n:
                    raise RuntimeError('libdeflate did not produce a Deflate stream')
                # ZIP32 Deflate, fixed ASCII filenames and DOS date 1980-01-01.
                common = (20, 0, 8, 0, 0x21, binascii.crc32(data), n, len(data), len(name), 0)
                off = out.tell()
                out.write(struct.pack('<I5H3I2H', 0x04034B50, *common) + name)
                out.write(memoryview(buf).cast('B')[:n])
                central.extend(struct.pack('<I6H3I5H2I', 0x02014B50, 20, *common, 0, 0, 0, 0, off) + name)
            off = out.tell()
            out.write(central)
            out.write(struct.pack('<I4H2IH', 0x06054B50, 0, 0, len(files), len(files), len(central), off, 0))
    finally:
        d.libdeflate_free_compressor(compressor)


def package(exe, readme, out, use_libdeflate=False):
    files = [('DelveOrDefend.exe', exe), ('README.txt', readme)]
    with zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for name, data in files:
            z.writestr(name, data)
    if use_libdeflate:
        trial = out.with_suffix('.libdeflate.zip')
        libdeflate(trial, files)
        if trial.stat().st_size < out.stat().st_size:
            os.replace(trial, out)
    with zipfile.ZipFile(out) as z:
        if z.testzip() or z.read('DelveOrDefend.exe') != exe or z.read('README.txt') != readme:
            raise RuntimeError('packaging verification failed')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('input_exe', type=Path, help='unstripped unsigned EXE; not modified')
    p.add_argument('readme', type=Path)
    p.add_argument('output_zip', type=Path, help='new path; never replaces an existing file')
    p.add_argument('--strip-tool', default='x86_64-w64-mingw32-objcopy')
    p.add_argument('--strip', choices=['all', 'debug'], default='all')
    p.add_argument('--libdeflate', action='store_true', help='try compatible ZIP Deflate via optional libdeflate')
    a = p.parse_args()
    if a.output_zip.exists():
        p.error('output ZIP already exists')
    raw = a.input_exe.read_bytes()
    original_layout = pe_layout(raw)
    with tempfile.TemporaryDirectory(dir=a.output_zip.parent) as d:
        stripped = Path(d, 'stripped.exe')
        subprocess.run([a.strip_tool, '--strip-' + a.strip, str(a.input_exe), str(stripped)], check=True)
        candidate = restore_bfd_flags(stripped.read_bytes(), original_layout)
        if pe_layout(candidate) != original_layout:
            raise RuntimeError('refusing output: non-debug PE layout or section bytes changed')
        notes = a.readme.read_bytes()
        baseline_zip, candidate_zip = Path(d, 'baseline.zip'), Path(d, 'candidate.zip')
        package(raw, notes, baseline_zip, a.libdeflate)
        package(candidate, notes, candidate_zip, a.libdeflate)
        base_bytes, trial_bytes = baseline_zip.stat().st_size, candidate_zip.stat().st_size
        if len(candidate) >= len(raw) or trial_bytes >= base_bytes:
            raise RuntimeError('strip-and-repack did not shrink both the EXE and ZIP')
        # Hard link to publish without ever overwriting an existing output; same directory/filesystem.
        os.link(candidate_zip, a.output_zip)
    print(f'EXE {len(raw)} -> {len(candidate)} bytes; ZIP {base_bytes} -> {trial_bytes} bytes')
    print('Verified unsigned PE layout, all non-debug section bytes, CRC and ZIP contents.')
    print('Run on native Windows before publication; keep the original EXE for debugging.')


if __name__ == '__main__':
    main()
