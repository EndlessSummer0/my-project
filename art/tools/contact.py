"""Debug: python3 contact.py <name prefix> [px per unit] -> cs_<prefix>.png contact sheet of the cut pictures."""
from PIL import Image, ImageDraw
import sys
import os
G=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','game')+'/'
man=[l.split() for l in open(G+'manifest.txt') if not l.startswith('#')]
pref=sys.argv[1]; U=float(sys.argv[2]) if len(sys.argv)>2 else 5  # px per unit
items=[m for m in man if m[0].startswith(pref)]
cw=int(sys.argv[3]) if len(sys.argv)>3 else 260; ch=int(sys.argv[4]) if len(sys.argv)>4 else 300
cols=min(6,len(items)); rows=(len(items)+cols-1)//cols
sheet=Image.new('RGBA',(cw*cols,ch*rows),(50,50,60,255)); d=ImageDraw.Draw(sheet)
for i,(n,ax,ay,upp,foot) in enumerate(items):
    ax,ay,upp,foot=map(float,(ax,ay,upp,foot))
    im=Image.open(G+n+'.png').convert('RGBA')
    s=upp*U
    if n.startswith(('icon','map','fx')): s=U*0+ (cw*0.7)/max(im.size)
    im2=im.resize((max(1,int(im.size[0]*s)),max(1,int(im.size[1]*s))))
    ox=(i%cols)*cw+cw//2; oy=(i//cols)*ch+int(ch*0.8)
    d.line((ox-60,oy,ox+60,oy),fill=(255,0,0)); d.line((ox,oy-5,ox,oy+5),fill=(255,0,0))
    px=ox-int(ax*s); py=oy-int(ay*s) + (0 if n.startswith(('icon','map','fx')) else 0)
    sheet.alpha_composite(im2,(px,py))
    d.text(((i%cols)*cw+4,(i//cols)*ch+4),n,fill=(255,255,0))
sheet.save('cs_'+pref+'.png')
