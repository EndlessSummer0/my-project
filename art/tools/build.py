"""Cuts the art sheets in art/source/ into the pictures in art/game/ and writes art/game/manifest.txt.
Asset preparation only (needs Python 3 + numpy + Pillow); the game itself is all C++.
Run: python3 art/tools/build.py   then: ./embed_art art/game art_data.hpp
"""
import os, numpy as np
from PIL import Image
import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lib import label, extract
import os
HERE=os.path.dirname(os.path.abspath(__file__))
I=os.path.join(HERE,'..','source')+'/'
OUT=os.path.join(HERE,'..','game')+'/'
os.makedirs(OUT, exist_ok=True)
for f in os.listdir(OUT): os.remove(OUT+f)
man=[]   # name ax ay upp footY

def save(name, im, ax, ay, upp, foot=0.0):
    im.quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT+name+'.png', optimize=True)
    man.append(f'{name} {ax:.1f} {ay:.1f} {upp:.5f} {foot:.1f}')

def resize(im, s):
    if abs(s-1)<1e-3: return im
    w,h=im.size
    # premultiplied resize so transparent edges stay clean
    a=np.array(im).astype(np.float32); al=a[:,:,3:4]/255.
    a[:,:,:3]*=al
    p=Image.fromarray(np.clip(a,0,255).astype(np.uint8))
    p=p.resize((max(1,round(w*s)),max(1,round(h*s))), Image.LANCZOS)
    b=np.array(p).astype(np.float32); al=b[:,:,3:4]/255.
    b[:,:,:3]=np.where(al>0, b[:,:,:3]/np.maximum(al,1e-3), 0)
    return Image.fromarray(np.clip(b,0,255).astype(np.uint8))

def band_cx(im, lo, hi):
    a=np.array(im)[:,:,3].astype(np.float32); h=a.shape[0]
    band=a[int(h*lo):max(int(h*lo)+1,int(h*hi))]
    xs=np.arange(a.shape[1]); w=band.sum(0)
    return float((w*xs).sum()/max(w.sum(),1))

def pad_top(im, n):
    if n<=0: return im
    out=Image.new('RGBA',(im.size[0],im.size[1]+n)); out.paste(im,(0,n)); return out

# ---------------- heroes ----------------
HEROES={'swordsman':I+'hero_swordsman.webp','archer':I+'hero_archer.webp','berserker':I+'hero_berserker.webp','mage':I+'hero_mage_sheet.png','rogue':I+'hero_rogue.webp','paladin':I+'hero_paladin_sheet.png'}
HERO_UNITS=40.0     # idle bounding box height in game units
POSE_PX=260         # idle height in the stored PNG
POSES=['idle','attack','skill','hurt']
walk_arr,walk_lab,walk_d,walk_info=label(I+'walk_relics_map_fx.webp')
WALK_ROWS=[0,175,345,515,690,845,1024]
def walk_key(cx,cy):
    if cx>820: return None
    r=next(i for i in range(6) if WALK_ROWS[i]<=cy<WALK_ROWS[i+1])
    c=int(round((cx-78)/133.4)); return (r,max(0,min(5,c)))
from lib import cell
WCOL=[0,148,280,413,545,677,820]
walks={(r,c):cell(walk_arr,(WCOL[c],WALK_ROWS[r],WCOL[c+1],WALK_ROWS[r+1])) for r in range(6) for c in range(6)}
for hi,(cls,f) in enumerate(HEROES.items()):
    arr,lab,d,info=label(f, thr=20 if cls=='paladin' else 40)
    cells=extract(arr,lab,d,info,lambda cx,cy: int(cx//500) if cy<640 else None, minarea=150)
    idle,(ix,iy)=cells[0]
    base=iy+idle.size[1]           # feet line of the whole sheet
    s=POSE_PX/idle.size[1]
    upp=HERO_UNITS/POSE_PX
    for k,name in enumerate(POSES):
        im,(x0,y0)=cells[k]
        im=resize(im,s)
        ax=band_cx(im,0.85,1.0) if k!=3 else band_cx(im,0.85,1.0)
        ay=(base-y0)*s
        save(f'hero_{cls}_{name}',im,ax,ay,upp,17.0)
    # walk frames: same on-screen height as idle
    hs=[walks[(hi,c)][0].size[1] for c in range(6)]
    med=sorted(hs)[3]
    ws=(POSE_PX*0.95)/med*0.5     # store at half the pose resolution (they are drawn small)
    wupp=HERO_UNITS*0.95/(med*ws)
    cxs=[]
    frames=[]
    for c in range(6):
        im,_=walks[(hi,c)]
        im=resize(im,ws); frames.append(im)
    bot=max(im.size[1] for im in frames)
    for c,im in enumerate(frames):
        ax=band_cx(im,0.3,0.6); ay=im.size[1]
        save(f'walk_{cls}_{c}',im,ax,ay,wupp,17.0)

# ---------------- monsters ----------------
arr,lab,d,info=label(I+'monsters.webp')
ROWY=[0,290,610,1024]
def mkey(cx,cy):
    r=next(i for i in range(3) if ROWY[i]<=cy<ROWY[i+1]); return (r,int(cx//384))
mons=extract(arr,lab,d,info,mkey,minarea=200)
GRID={(0,0):'slime',(0,1):'bat',(0,2):'skeleton',(0,3):'lizard',(1,0):'shaman',(1,1):'wraith',(1,2):'ogre',(1,3):'golem',
      (2,0):'mimic',(2,1):'demon',(2,2):'dragon',(2,3):'queen'}
# height in game units, where the feet are (local y), whether the sheet faces left
MON={'slime':(20,17,False),'bat':(24,6,False),'skeleton':(40,18,False),'lizard':(38,18,True),'shaman':(38,18,False),
     'wraith':(42,14,False),'ogre':(46,18,False),'golem':(46,18,False),'mimic':(28,17,False),'demon':(46,18,False),
     'dragon':(52,18,True),'queen':(50,18,False)}
for key,name in GRID.items():
    im,_=mons[key]
    units,foot,flip=MON[name]
    if flip: im=im.transpose(Image.FLIP_LEFT_RIGHT)
    s=min(1.0, 300/im.size[1])
    im=resize(im,s)
    save('mon_'+name,im,im.size[0]/2,im.size[1],units/im.size[1],foot)

# ---------------- overview sheet: backgrounds, props, items ----------------
ov=Image.open(I+'overview_bg_props_items.webp').convert('RGBA')
BGX=[(423,646),(653,883),(891,1122)]; BGY=[(29,176),(185,316),(325,460)]
BGN=['cellar','catacombs','swamp','crypt','ogrehall','forge','lair','hell','throne']
for i,n in enumerate(BGN):
    (x0,x1),(y0,y1)=BGX[i%3],BGY[i//3]
    im=ov.crop((x0+4,y0+4,x1-4,y1-4)).convert('RGB')
    im.save(OUT+'bg_'+n+'.png',optimize=True); man.append(f'bg_{n} 0 0 1 0')
arr,lab,d,info=label(I+'overview_bg_props_items.webp')
PROPX=[(0,177,'merchant'),(177,288,'campfire'),(288,395,'chest'),(395,502,'chest_open'),(502,660,'door')]
def pkey(cx,cy):
    if cy<578 or cx>660: return None
    for a,b,n in PROPX:
        if a<=cx<b: return n
props=extract(arr,lab,d,info,pkey,minarea=150)
PROPU={'merchant':(44,18),'campfire':(22,14),'chest':(22,14),'chest_open':(24,14),'door':(40,20)}
for n,(im,_) in props.items():
    u,foot=PROPU[n]
    save('prop_'+n,im,im.size[0]/2,im.size[1],u/im.size[1],foot)
ITX=[707,783,855,928,1001,1076]; ITY=[505,570,636,707]
ITEMS={(0,0):'sword',(0,1):'bow',(0,2):'axe',(0,3):'staff',(0,4):'daggers',(0,5):'mace',
       (1,0):'armor_light',(1,1):'armor_heavy',(1,2):'ring',(1,3):'potion',(1,4):'ether',
       (3,0):'coinbag',(3,1):'bomb',(2,0):'scroll'}
def ikey(cx,cy):
    if cx<660 or cy<466: return None
    r=min(range(4),key=lambda i:abs(ITY[i]-cy)); c=min(range(6),key=lambda i:abs(ITX[i]-cx))
    return ITEMS.get((r,c))
items=extract(arr,lab,d,info,ikey,minarea=40)
def icon(name, im):
    m=max(im.size); save(name,im,im.size[0]/2,im.size[1]/2,1.0/m,0)
for n,(im,_) in items.items(): icon('icon_'+n,im)
# satchel and tooth come from the first overview sheet
arr4,lab4,d4,info4=label(I+'overview_old_items.webp')
def k4(cx,cy):
    if abs(cy-595)<20 and abs(cx-756)<25: return 'satchel'
    if abs(cy-709)<25 and abs(cx-1023)<25: return 'tooth'
o4=extract(arr4,lab4,d4,info4,k4,minarea=40)
for n,(im,_) in o4.items(): icon('icon_'+n,im)

# ---------------- relics, map icons, effects (sheet 12) ----------------
RX=[905,1041,1183,1313,1447]
RN=['dragonscale','crown','heart','charm','warpaint']
def rkey(cx,cy):
    if cx<830 or cy>300: return None
    return RN[min(range(5),key=lambda i:abs(RX[i]-cx))]
for n,(im,_) in extract(walk_arr,walk_lab,walk_d,walk_info,rkey,minarea=40).items(): icon('icon_'+n,im)
mp=Image.open(I+'walk_relics_map_fx.webp').convert('RGBA')
MN=['fight','elite','shop','rest','treasure','boss']
x0,x1=826,1522
for i,n in enumerate(MN):
    a=x0+(x1-x0)*i/6; b=x0+(x1-x0)*(i+1)/6
    im=mp.crop((int(a),350,int(b),512))
    bb=im.getchannel('A').point(lambda v:255 if v>8 else 0).getbbox(); im=im.crop(bb)
    icon('map_'+n,im)
EX1=[882,1024,1175,1324,1456]; EX2=[883,1037,1172,1313,1455]
EN1=['arrow','venom_arrow','fireball','ice','orb']; EN2=['dagger','explosion','smoke','shield','ring']
def ekey(cx,cy):
    if cx<820 or cy<600: return None
    if cy<760: return EN1[min(range(5),key=lambda i:abs(EX1[i]-cx))]
    return EN2[min(range(5),key=lambda i:abs(EX2[i]-cx))]
for n,(im,_) in extract(walk_arr,walk_lab,walk_d,walk_info,ekey,minarea=40).items(): icon('fx_'+n,im)

open(OUT+'manifest.txt','w').write('# name anchorX anchorY unitsPerPixel footY  (generated, sizes in game units)\n'+'\n'.join(man)+'\n')
print(len(man),'sprites')
