import json,sys,time
from multiprocessing import Pool
from ftr2 import *
from corpus import CORPUS
import cmp
for k,t in CORPUS.items():
    if k not in cmp.REFS:
        c=cmp.ref_cov(k)
        if c.max()>0.02: cmp.REFS[k]=cmp.crop(c)
KEYS=[k for k in CORPUS if k in cmp.REFS]
def one(args):
    name,p,sz,ph=args
    d={}
    for k in KEYS:
        c=render(p,sz,CORPUS[k],subpix=1,phase=ph)
        if c.max()<=.02: d[k]=(9,0,0);continue
        c=cmp.crop(c);d[k]=(cmp.best_diff(cmp.REFS[k],c),c.shape[1]-cmp.REFS[k].shape[1],c.shape[0]-cmp.REFS[k].shape[0])
    return name,sz,ph,d
if __name__=='__main__':
    F={'COOPBL':(FONTS['COOPBL'],18.0),'Antique':(FONTS['Antique'],18.0),'StdBlack':(FONTS['CooperStar-Black' if 0 else 'StdBlack'],17.0),
       'ProPoster':('/tmp/fonts/user_new/owf/Cooper Black Pro Poster/Cooper Black Pro Poster.ttf',18.25),'StarBlack':(FONTS['StarBlack'],17.5),'StarXB':(FONTS['StarXB'],18.5)}
    jobs=[(n,p,sz+o,ph) for n,(p,sz) in F.items() for o in np.arange(-1,1.01,0.25) for ph in (0,.25,.5,.75)]
    t=time.time()
    with Pool(8) as pool: res=pool.map(one,jobs)
    out={}
    for n,sz,ph,d in res:
        m=np.mean([v[0] for v in d.values()]);pooled=m
        if n not in out or m<out[n]['mean']:out[n]={'mean':m,'sz':sz,'ph':ph,'d':d}
    json.dump(out,open('full.json','w'))
    for n,v in sorted(out.items(),key=lambda x:x[1]['mean']):print(n,round(v['mean'],3),v['sz'],v['ph'],len(KEYS))
    print(time.time()-t)
