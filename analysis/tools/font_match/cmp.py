import numpy as np, glob, sys
from PIL import Image, ImageFont, ImageDraw
REF='/home/fezjo/Games/wurmiemania-rust/game/assets/items/'
WORDS={'bonus':'Bonus:','background_effect':'Background Effect:','sounds':'Sounds:','music':'Music:','speech':'Speech:','score_limit':'Games:','game_time':'Game Time:','color':'Color','starting_position':'Starting Position:'}
def ref_cov(n):
    a=np.array(Image.open(REF+n+'_sa.png').convert('RGBA')).astype(float)
    return a[...,:3].max(2)*a[...,3]/65025
def crop(c,th=0.02):
    ys,xs=np.where(c>th)
    return c[ys.min():ys.max()+1, xs.min():xs.max()+1]
REFS={n:crop(ref_cov(n)) for n in WORDS}
def best_diff(r,c,S=2):
    """r,c coverage arrays (cropped to ink bbox). Pad and search shifts; return min L1 / ref ink"""
    H=max(r.shape[0],c.shape[0])+2*S; W=max(r.shape[1],c.shape[1])+2*S
    R=np.zeros((H,W));R[S:S+r.shape[0],S:S+r.shape[1]]=r
    best=1e9
    for dy in range(-S,S+1):
        for dx in range(-S,S+1):
            C=np.zeros((H,W));y0=S+dy;x0=S+dx
            C[y0:y0+c.shape[0],x0:x0+c.shape[1]]=c
            best=min(best,np.abs(R-C).sum())
    return best/r.sum()
def pil_render(font,text,pad=8):
    w=int(font.getlength(text))+2*pad+20;h=int(font.size*2)+2*pad
    im=Image.new('L',(w,h),0);ImageDraw.Draw(im).text((pad,pad),text,font=font,fill=255)
    return np.array(im)/255.
def score(render,verbose=False):
    tot=0;out={}
    for n,t in WORDS.items():
        c=render(t)
        if c.max()<=0.02: return 9,{}
        c=crop(c);d=best_diff(REFS[n],c);out[n]=(round(d,3),c.shape[1]-REFS[n].shape[1],c.shape[0]-REFS[n].shape[0]);tot+=d
    return tot/len(WORDS),out
FONTS={
 'COOPBL':'/tmp/fonts/COOPBL.ttf','StdBlack':'/tmp/fonts/cooper_std/CooperBlackStd.otf',
 'StarBlack':'/tmp/fonts/CooperStar-Black.ttf','StarXB':'/tmp/fonts/CooperStar-ExtraBold.ttf',
 'ProPoster':'/tmp/fonts/CooperBlackProPoster.ttf','ProPoster2':'/tmp/fonts/CooperBlackProPoster2.ttf',
 'Poster':'/tmp/fonts/user_new/poster/Cooper-Black-Poster Regular/Cooper-Black-Poster Regular.ttf',
 'Cond':'/tmp/fonts/CooperBlackCondensed.ttf',
 'Antique':'/home/fezjo/Downloads/cooper-becker-antique.ttf',
 'AntiqueCond':glob.glob('/tmp/fonts/user_antique/*/*.ttf')[0],
}
if __name__=='__main__':
    res=[]
    for k,p in FONTS.items():
        for sz in np.arange(12,26.01,0.5):
            try: f=ImageFont.truetype(p,float(sz))
            except Exception as e: print(k,e);break
            s,o=score(lambda t:pil_render(f,t));res.append((s,k,sz,o))
    res.sort(key=lambda x:x[0])
    for s,k,sz,o in res[:15]:
        print(f'{s:.3f} {k} {sz}', {n:v for n,v in list(o.items())[:3]})
    print('best per font');seen=set()
    for s,k,sz,o in res:
        if k not in seen: seen.add(k);print(f'{s:.3f} {k} {sz}')
