"""Removes the white background / frame lines from the raw Mage and Paladin sheets -> art/source/hero_*_sheet.png."""
import numpy as np
from PIL import Image
from collections import deque
import os
HERE=os.path.dirname(os.path.abspath(__file__))
I=os.path.join(HERE,'..','source')+'/'
def flood_white(cell):
    a=cell.astype(int); h,w=a.shape[:2]
    rgb=a[:,:,:3]; mn=rgb.min(2); mx=rgb.max(2)
    white=(mn>226)&((mx-mn)<20)
    bg=np.zeros((h,w),bool); q=deque()
    for x in range(w):
        for y in (0,h-1):
            if white[y,x] and not bg[y,x]: bg[y,x]=True; q.append((y,x))
    for y in range(h):
        for x in (0,w-1):
            if white[y,x] and not bg[y,x]: bg[y,x]=True; q.append((y,x))
    while q:
        y,x=q.popleft()
        for ny,nx in ((y+1,x),(y-1,x),(y,x+1),(y,x-1)):
            if 0<=ny<h and 0<=nx<w and white[ny,nx] and not bg[ny,nx]: bg[ny,nx]=True; q.append((ny,nx))
    # enclosed white pockets (gaps between arm and body)
    seen=bg.copy()
    for y in range(h):
        for x in range(w):
            if white[y,x] and not seen[y,x]:
                comp=[(y,x)]; seen[y,x]=True; q=deque([(y,x)])
                while q:
                    cy,cx=q.popleft()
                    for ny,nx in ((cy+1,cx),(cy-1,cx),(cy,cx+1),(cy,cx-1)):
                        if 0<=ny<h and 0<=nx<w and white[ny,nx] and not seen[ny,nx]: seen[ny,nx]=True; q.append((ny,nx)); comp.append((ny,nx))
                # only flat paper-white pockets, never the bright middle of a glow
                ys=np.array([p[0] for p in comp]); xs=np.array([p[1] for p in comp])
                flat=(mn[ys,xs]>247).mean()>0.9 and ((mx-mn)[ys,xs]<6).mean()>0.9
                if len(comp)>250 and flat:
                    bg[ys,xs]=True
    out=cell.copy(); out[:,:,3]=np.where(bg,0,out[:,:,3])
    # soften light fringe next to the removed background
    near=np.zeros_like(bg)
    near[1:]|=bg[:-1]; near[:-1]|=bg[1:]; near[:,1:]|=bg[:,:-1]; near[:,:-1]|=bg[:,1:]
    edge=near&~bg&(mn>170)
    al=np.clip((255-mn)/85.0,0.25,1.0)
    out[:,:,3]=np.where(edge,(out[:,:,3]*al).astype(np.uint8),out[:,:,3])
    return out
def sheet(cells, scale):
    S=Image.new('RGBA',(2000,667))
    for i,c in enumerate(cells):
        im=Image.fromarray(c)
        if scale!=1: im=im.resize((round(im.size[0]*scale),round(im.size[1]*scale)),Image.LANCZOS)
        S.alpha_composite(im,(i*500+(500-im.size[0])//2, 0))
    return S
m=np.array(Image.open(I+'hero_mage_raw.webp').convert('RGBA'))
mx=[(8,499),(505,996),(1003,1494),(1500,1992)]
mc=[flood_white(m[83:577,a:b]) for a,b in mx]
sheet(mc,1.0).save(I+'hero_mage_sheet.png')
p=np.array(Image.open(I+'hero_paladin_raw.webp').convert('RGBA'))
px=[(3,372),(378,747),(753,1122),(1128,1497)]
pc=[p[3:497,a:b].copy() for a,b in px]
for i,c in enumerate(pc):
    al=c[:,:,3].astype(np.float32)
    al=np.clip((al-28)/(70-28),0,1)*al          # drop the faint haze, keep the glow
    if i==2:                                     # light beam: fade out towards the top of the cell
        h=al.shape[0]; y=np.arange(h,dtype=np.float32)[:,None]/(0.45*h)
        f=np.clip(y,0,1); f=f*f*(3-2*f)
        solid=c[:,:,3]>=250                      # the hero and the mace stay solid
        al=np.where(solid,al,al*f)
    c[:,:,3]=al.astype(np.uint8)
sheet(pc,1.3).save(I+'hero_paladin_sheet.png')
print('ok')
