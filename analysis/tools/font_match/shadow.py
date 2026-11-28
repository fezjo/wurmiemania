from ftr2 import *
from PIL import ImageFilter
import itertools
P=FONTS['COOPBL']
def place(c,shape,y0,x0):
    I=np.zeros(shape);h=min(c.shape[0],shape[0]-y0);w=min(c.shape[1],shape[1]-x0);I[y0:y0+h,x0:x0+w]=c[:h,:w];return I
def shadow(I,dx,dy,sig,k):
    S=np.roll(np.roll(I,dy,0),dx,1)
    S=np.array(Image.fromarray((np.clip(S,0,1)*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(sig)))/255.*k
    return I+S*(1-I)
def align(n,c):
    R=ref_cov(n);ys,xs=np.where(R>0.02);y0,x0=ys.min(),xs.min()
    best=None
    for dy in range(-2,3):
        for dx in range(-2,3):
            if y0+dy<0 or x0+dx<0:continue
            d=np.abs(place(c,R.shape,y0+dy,x0+dx)-R).sum()
            if best is None or d<best[0]:best=(d,y0+dy,x0+dx)
    return best[1:]
tests=['bonus','sounds','music','speech','color']
data={}
for n in tests:
    c=crop(render(P,18,WORDS[n]));R=np.array(Image.open(REF+n+'_sa.png').convert('RGBA')).astype(float)/255
    y0,x0=align(n,c);data[n]=(c,R,y0,x0)
res=[]
for dx,dy in itertools.product((3,4),(3,4)):
  for sig in (1.4,1.6,1.8,2.0,2.3):
    for k in (0.8,0.9,1.0):
        e=0
        for n,(c,R,y0,x0) in data.items():
            I=place(c,R.shape[:2],y0,x0);a=shadow(I,dx,dy,sig,k)
            e+=np.abs(a-R[...,3]).sum()
        res.append((e,dx,dy,sig,k))
res.sort();print(res[:5])
import json;json.dump(res[0],open('sh.json','w'))
