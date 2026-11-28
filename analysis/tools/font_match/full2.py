import json
from multiprocessing import Pool
from full import *
FS={'COOPBL':FONTS['COOPBL'],'Antique':FONTS['Antique'],'StdBlack':FONTS['StdBlack'],'ProPoster':'/tmp/fonts/user_new/owf/Cooper Black Pro Poster/Cooper Black Pro Poster.ttf','StarBlack':FONTS['StarBlack'],'StarXB':FONTS['StarXB'],'AntiqueCond':FONTS['AntiqueCond'],'Poster':FONTS['Poster']}
SK=[k for k in KEYS if k!='copyright']
def job(a):
    n,k=a;p=FS[n];best=None
    for sz in range(13,27):
        c=render(p,float(sz),CORPUS[k],subpix=1)
        if c.max()<=.02:continue
        c=cmp.crop(c);d=cmp.best_diff(cmp.REFS[k],c)
        if best is None or d<best[0]:best=(d,sz,c.shape[1]-cmp.REFS[k].shape[1],c.shape[0]-cmp.REFS[k].shape[0])
    return n,k,best
if __name__=='__main__':
    with Pool(12) as pool: res=pool.map(job,[(n,k) for n in FS for k in SK])
    out={n:{} for n in FS}
    for n,k,b in res: out[n][k]=b
    json.dump(out,open('full2.json','w'))
    for n in sorted(out,key=lambda n:np.mean([v[0] for v in out[n].values()])):
        v=out[n];print(n,'mean',round(np.mean([x[0] for x in v.values()]),3),'median',round(np.median([x[0] for x in v.values()]),3),'wins',sum(1 for k in SK if v[k][0]<=min(out[m][k][0] for m in out)+1e-9),'|w|>2:',sum(1 for x in v.values() if abs(x[2])>2))
    from collections import Counter;print(Counter(x[1] for x in out['COOPBL'].values()))
