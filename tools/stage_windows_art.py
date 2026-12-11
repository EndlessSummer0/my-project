from pathlib import Path
from shutil import copytree,copyfile
import hashlib, os, re, sys
import numpy as np
if len(sys.argv) not in (3,4): raise SystemExit('stage.py SOURCE BUILD [ART_DATA_OVERRIDE]')
source=Path(sys.argv[1]).resolve()
d=Path(sys.argv[2]).resolve()
if d == source or d in source.parents or (d.exists() and any(d.iterdir())):
    raise SystemExit('use a new empty build directory; existing files are not overwritten')
d.mkdir(parents=True,exist_ok=True)
header=Path(sys.argv[3]).resolve() if len(sys.argv)==4 else source/'art_data.hpp'
s=header.read_text(encoding='ascii')
offset=0
assets=[]
with (d/'game-assets.bin').open('wb') as raw:
    def convert(m):
        global offset
        name,length,nums=m.groups()
        n=int(length)
        a=np.fromstring(nums.strip().rstrip(','),dtype=np.uint8,sep=',')
        assert a.size==n,(name,n,a.size)
        b=a.tobytes()
        assert b.startswith((b'\x89PNG\r\n\x1a\n', b'\xff\xd8\xff')),(name,b[:8])
        raw.write(b)
        assets.append((name,n,hashlib.sha256(b).hexdigest()))
        x=f'#define {name} (DQ_GAME_ART + {offset}u)\n'
        offset+=n
        return x
    s=re.sub(r'static const unsigned char (ART_\d+)\[(\d+)\] = \{(.*?)\n\};\n',convert,s,flags=re.S)
cnt=int(re.search(r'ART_BLOB_COUNT = (\d+);',s).group(1))
assert len(assets)==cnt and sum(n for _,n,_ in assets)==offset and len(set(q[0] for q in assets))==cnt
out=s.replace('#pragma once','#pragma once\n\nextern "C" const unsigned char DQ_GAME_ART[];',1)
(d/'art_data.hpp').write_text(out,encoding='ascii')
(d/'assets.s').write_text('.section .rdata$assets,"dr"\n.global DQ_GAME_ART\nDQ_GAME_ART:\n.incbin "game-assets.bin"\n',encoding='ascii')
copytree(source/'src',d/'src',dirs_exist_ok=True)
for f in ['font_data.hpp','dungeon_sfml.cpp']:
    copyfile(source/f,d/f)
(d/'asset-hashes.txt').write_text(''.join(f'{k} {n} {h}\n' for k,n,h in assets))
print(f'{len(assets)} exact packed art blobs ({offset:,} bytes) from {header}')
