import base64,io,glob
from ftr2 import *
F=dict(FONTS)
F['ProPoster']='/tmp/fonts/user_new/owf/Cooper Black Pro Poster/Cooper Black Pro Poster.ttf'
F['ProPosterWeb']=glob.glob('/tmp/fonts/user_new/owf/Cooper Black Pro Poster/Web Fonts/*.ttf')[0]
F['ProPoster2']='/tmp/fonts/CooperBlackProPoster2.ttf';F['CondBlack']='/tmp/fonts/CooperBlackCondensed.ttf'
ok={}
for k,p in F.items():
    try: ft.Face(p).get_char_index('A');ok[k]=p
    except Exception as e: print('skip',k,e)
def sc(p,sz,ph):
    try: return score(lambda t:render(p,sz,t,subpix=1,phase=ph))
    except Exception as e: return (9,{})
rows=[]
for k,p in ok.items():
    best=None
    for sz in np.arange(13,27.01,0.25):
        for ph in (0,0.25,0.5,0.75):
            s,o=sc(p,sz,ph)
            if best is None or s<best[0]:best=(s,sz,ph,o)
    rows.append((k,p)+best);print(k,round(best[0],3),best[1],best[2])
rows.sort(key=lambda r:r[2])
def align(R,C):
    H=max(R.shape[0],C.shape[0])+4;W=max(R.shape[1],C.shape[1])+6;best=None
    for dy in range(-2,3):
        for dx in range(-2,3):
            A=np.zeros((H,W));B=np.zeros((H,W));A[2:2+R.shape[0],3:3+R.shape[1]]=R
            y0=2+dy;x0=3+dx
            if y0<0 or x0<0:continue
            h=min(C.shape[0],H-y0);w=min(C.shape[1],W-x0);B[y0:y0+h,x0:x0+w]=C[:h,:w]
            d=np.abs(A-B).sum()
            if best is None or d<best[0]:best=(d,A,B)
    return best[1],best[2]
def b64(a,Z):
    im=Image.fromarray((np.clip(a,0,1)*255+.5).astype(np.uint8)).convert('RGB') if a.ndim==2 else Image.fromarray((np.clip(a,0,1)*255+.5).astype(np.uint8))
    im=im.resize((im.width*Z,im.height*Z),Image.NEAREST);b=io.BytesIO();im.save(b,'PNG');return base64.b64encode(b.getvalue()).decode()
Z=4
h=['<!doctype html><meta charset=utf-8><title>Volume label font comparison</title><style>body{background:#1b1b22;color:#ddd;font:14px system-ui;margin:16px}img{image-rendering:pixelated;display:block}.f{border-top:2px solid #555;margin-top:18px;padding-top:8px}.w{display:flex;gap:6px;align-items:flex-start;margin:4px 0;flex-wrap:wrap}.c{font-size:11px;color:#999}b{color:#fff}.g{color:#7c7}</style>']
h.append('<h2>Reference vs. every font — same renderer, same pipeline</h2><p>Each row: <b>reference</b> | <b>candidate</b> | <b>overlay</b> (red = only reference, cyan = only candidate, white = both). Grayscale coverage, no thresholds. Each face rendered unhinted with sub-pixel pen at its own best size/phase (13–27 px). Score = mean |ref−cand| coverage / ref ink over 9 words (lower is better). Zoom 4×.</p>')
for k,p,s,sz,ph,o in rows:
    h.append(f'<div class=f><h3>{k} &nbsp; <span class=g>score {s:.3f}</span> &nbsp; <span class=c>size {sz}px, phase {ph} — {p}</span></h3>')
    for n,t in WORDS.items():
        R=REFS[n];C=crop(render(p,sz,t,subpix=1,phase=ph));A,B=align(R,C)
        tr=[np.stack([x]*3,2) for x in (A,B)]+[np.stack([A,B,B],2)]
        d=o[n] if n in o else ('?',0,0)
        h.append('<div class=w>'+''.join(f'<img src="data:image/png;base64,{b64(x,Z)}">' for x in tr)+f'<span class=c>{t}<br>err {d[0]} Δw {d[1]} Δh {d[2]}</span></div>')
    h.append('</div>')
open('/home/fezjo/Games/wurmiemania-rust/analysis/tools/font_match/compare.html','w').write(''.join(h))
