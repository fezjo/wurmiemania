from ftr2 import *
P=FONTS['COOPBL']
import ftr2
def r(t,ph,sz=18):
    return render(P,sz,t,subpix=1,phase=ph)
res=[]
for ph in np.arange(0,1,0.125):
    s,o=score(lambda t:r(t,ph));res.append((s,ph))
res.sort();print(res[:5])
ph=res[0][1]
s,o=score(lambda t:r(t,ph));print(s)
for n,v in o.items():print(n,v)
# visual
Z=5
rows=[]
for n,t in WORDS.items():
    R=REFS[n];C=crop(r(t,ph))
    H=max(R.shape[0],C.shape[0])+4;W=max(R.shape[1],C.shape[1])+6
    # align by best shift
    best=None
    for dy in range(-2,3):
        for dx in range(-2,3):
            A=np.zeros((H,W));B=np.zeros((H,W));A[2:2+R.shape[0],3:3+R.shape[1]]=R
            y0=2+dy;x0=3+dx
            if y0<0 or x0<0: continue
            B[y0:y0+C.shape[0],x0:x0+C.shape[1]]=C[:H-y0,:W-x0]
            d=np.abs(A-B).sum()
            if best is None or d<best[0]:best=(d,A,B)
    d,A,B=best
    diff=np.stack([A,B,B],2)  # ref red, cand cyan -> white where equal
    diff=np.stack([A,(A+B)/2*0+B*0.0+np.minimum(A,B)*0+B,B],2)
    trip=[np.stack([x]*3,2) for x in (A,B)]+[np.stack([A,B,B],2)]
    row=np.concatenate([np.pad(t_,((0,0),(0,3),(0,0))) for t_ in trip],1)
    rows.append(row)
Wm=max(x.shape[1] for x in rows)
rows=[np.pad(x,((0,3),(0,Wm-x.shape[1]),(0,0))) for x in rows]
im=Image.fromarray((np.concatenate(rows,0)*255).astype(np.uint8)).convert('RGB')
im=im.resize((im.width*Z,im.height*Z),Image.NEAREST);im.save('cmp.png');print(im.size)
