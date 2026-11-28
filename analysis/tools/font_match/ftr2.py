import numpy as np, freetype as ft
from freetype import *
from cmp import *
def render(path,size,text,xs=1.0,subpix=0,round_adv=False,yfrac=0.0,pad=8,flags=FT_LOAD_NO_HINTING,track=0.0,embolden=0,phase=0.0):
    face=ft.Face(path);face.set_char_size(int(round(size*64)))
    W=int(size*len(text)*1.3)+2*pad;H=int(size*2)+2*pad
    img=np.zeros((H,W));pen=float(pad)+phase;base=pad+int(size*1.3)
    for ch in text:
        gi=face.get_char_index(ch)
        fx=(pen-np.floor(pen)) if subpix else 0.0
        if subpix==2: fx=round(fx*4)/4
        mat=ft.Matrix(int(xs*0x10000),0,0,0x10000)
        face.set_transform(mat,ft.Vector(int(fx*64),int(yfrac*64)))
        face.load_glyph(gi,flags|FT_LOAD_RENDER)
        g=face.glyph;bm=g.bitmap
        x=int(np.floor(pen))+g.bitmap_left;y=base-g.bitmap_top
        if bm.width:
            a=np.array(bm.buffer,dtype=np.uint8).reshape(bm.rows,bm.pitch)[:,:bm.width]/255.
            img[y:y+bm.rows,x:x+bm.width]=np.maximum(img[y:y+bm.rows,x:x+bm.width],a)
        adv=g.advance.x/64
        pen+=(round(adv) if round_adv else adv)*1.0+track
    return img
if __name__=='__main__':
    res=[]
    for sub in (0,1,2):
      for sz in np.arange(17.5,18.51,0.125):
        for xs in (0.97,0.98,0.99,1.0,1.01,1.02,1.03):
            s,o=score(lambda t:render(FONTS['COOPBL'],sz,t,xs=xs,subpix=sub));res.append((s,sub,sz,xs))
    res.sort()
    for r in res[:12]:print(r)
