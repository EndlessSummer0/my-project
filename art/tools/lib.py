import numpy as np
from PIL import Image
from collections import deque
def label(path, thr=40, down=2, dil=1):
    im = Image.open(path).convert('RGBA'); arr = np.array(im)
    a = arr[:,:,3]; H,W = a.shape; h,w = H//down, W//down
    m = a[:h*down,:w*down].reshape(h,down,w,down).max(axis=(1,3)) > thr
    d = m.copy()
    for _ in range(dil):
        e = d.copy(); e[1:]|=d[:-1]; e[:-1]|=d[1:]; e[:,1:]|=d[:,:-1]; e[:,:-1]|=d[:,1:]; d=e
    lab = np.zeros((h,w),np.int32); n=0; info={}
    for y in range(h):
        for x in range(w):
            if d[y,x] and not lab[y,x]:
                n+=1; q=deque([(y,x)]); lab[y,x]=n; cnt=0; sx=sy=0; x0=x1=x; y0=y1=y
                while q:
                    cy,cx=q.popleft(); cnt+=1; sx+=cx; sy+=cy
                    x0=min(x0,cx);x1=max(x1,cx);y0=min(y0,cy);y1=max(y1,cy)
                    for ny,nx in ((cy+1,cx),(cy-1,cx),(cy,cx+1),(cy,cx-1)):
                        if 0<=ny<h and 0<=nx<w and d[ny,nx] and not lab[ny,nx]:
                            lab[ny,nx]=n; q.append((ny,nx))
                info[n]=dict(area=cnt*down*down, cx=sx/cnt*down, cy=sy/cnt*down, box=(x0*down,y0*down,(x1+1)*down,(y1+1)*down))
    return arr, lab, down, info
def extract(arr, lab, down, info, keyfn, minarea=60):
    groups={}
    for n,i in info.items():
        if i['area']<minarea: continue
        k=keyfn(i['cx'],i['cy'])
        if k is None: continue
        groups.setdefault(k,[]).append(n)
    out={}
    H,W=arr.shape[:2]
    for k,ns in groups.items():
        sel=np.isin(lab,ns)
        full=np.repeat(np.repeat(sel,down,0),down,1)
        full=np.pad(full,((0,H-full.shape[0]),(0,W-full.shape[1])))
        ys,xs=np.nonzero(full)
        y0,y1,x0,x1=ys.min(),ys.max()+1,xs.min(),xs.max()+1
        crop=arr[y0:y1,x0:x1].copy()
        crop[:,:,3]=np.where(full[y0:y1,x0:x1],crop[:,:,3],0)
        # trim faint alpha
        aa=crop[:,:,3]>8
        ys,xs=np.nonzero(aa); crop=crop[ys.min():ys.max()+1, xs.min():xs.max()+1]
        out[k]=(Image.fromarray(crop),(x0+xs.min(),y0+ys.min()))
    return out

def cell(path_or_arr, box, keep=0.04):
    """Crop a grid cell and drop small bits of neighbours that poke into it."""
    import tempfile
    arr = path_or_arr if isinstance(path_or_arr,np.ndarray) else np.array(Image.open(path_or_arr).convert('RGBA'))
    x0,y0,x1,y1=box
    sub=arr[y0:y1,x0:x1].copy()
    tmp=tempfile.mktemp(suffix='.png'); Image.fromarray(sub).save(tmp)
    a,lab,d,info=label(tmp,down=1,dil=1)
    os.remove(tmp)
    big=max(i['area'] for i in info.values())
    ns=[n for n,i in info.items() if i['area']>=big*keep]
    sel=np.isin(lab,ns)
    sub[:,:,3]=np.where(sel,sub[:,:,3],0)
    al=sub[:,:,3]>8; ys,xs=np.nonzero(al)
    return Image.fromarray(sub[ys.min():ys.max()+1,xs.min():xs.max()+1]),(x0+xs.min(),y0+ys.min())
import os
