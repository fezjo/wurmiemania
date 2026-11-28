import json
from full2 import *
from gen import align,b64
out=json.load(open('full2.json'))
order=sorted(out,key=lambda n:np.mean([v[0] for v in out[n].values()]))
shown=SK[::6]
Z=3
h=['<!doctype html><meta charset=utf-8><title>Font comparison — all labels</title><style>body{background:#1b1b22;color:#ddd;font:14px system-ui;margin:16px}img{image-rendering:pixelated;display:block}.f{border-top:2px solid #555;margin-top:18px;padding-top:8px}.w{display:flex;gap:6px;align-items:flex-start;margin:3px 0}.c{font-size:11px;color:#999}b{color:#fff}.g{color:#7c7}table{border-collapse:collapse}td,th{padding:3px 10px;border-bottom:1px solid #444;text-align:right}</style>']
h.append(f'<h2>Reference vs every font over all {len(SK)} text labels</h2><p>Each label is rendered unhinted with sub-pixel pen at the font\'s best <b>integer</b> pixel size for that label (13–26), identical pipeline for every font. Error = Σ|ref−cand| coverage / ref ink, after best ±2 px shift. Lower is better. Excluded: the © copyright line (different, smaller text).</p><table><tr><th>font<th>mean err<th>median<th>labels won<th>|Δwidth|&gt;2 px</tr>')
for n in order:
    v=out[n];h.append(f'<tr><td>{n}<td>{np.mean([x[0] for x in v.values()]):.3f}<td>{np.median([x[0] for x in v.values()]):.3f}<td>{sum(1 for k in SK if v[k][0]<=min(out[m][k][0] for m in out)+1e-9)}<td>{sum(1 for x in v.values() if abs(x[2])>2)}</tr>')
h.append('</table><p class=c>Cooper Black size chosen: 18px for 162 labels, 17px for 18, 19px for 4.</p>')
for n in order[:5]:
    p=FS[n];v=out[n]
    h.append(f'<div class=f><h3>{n} <span class=g>mean {np.mean([x[0] for x in v.values()]):.3f}</span> <span class=c>— every 6th label: ref | candidate | overlay (red=ref only, cyan=cand only)</span></h3>')
    for k in shown:
        d,sz,dw,dh=v[k];R=cmp.REFS[k];C=cmp.crop(render(p,float(sz),CORPUS[k],subpix=1));A,B=align(R,C)
        tr=[np.stack([x]*3,2) for x in (A,B)]+[np.stack([A,B,B],2)]
        h.append('<div class=w>'+''.join(f'<img src="data:image/png;base64,{b64(x,Z)}">' for x in tr)+f'<span class=c>{CORPUS[k]}<br>{sz}px err {d:.2f} Δw {dw}</span></div>')
    h.append('</div>')
open('/home/fezjo/Games/wurmiemania-rust/analysis/tools/font_match/compare_all.html','w').write(''.join(h))
