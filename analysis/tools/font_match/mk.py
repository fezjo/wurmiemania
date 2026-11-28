from shadow import *
c=crop(render(P,18,'Volume:'));print('ink',c.shape)
I=place(c,(32,128),1,1);a=shadow(I,3,3,1.6,1.0)
rgb=np.where(a>0,I/np.maximum(a,1e-6),0)
out=np.dstack([rgb,rgb,rgb,a]);Image.fromarray((np.clip(out,0,1)*255+0.5).astype(np.uint8),'RGBA').save('/home/fezjo/Games/wurmiemania-rust/game/assets/custom/volume_sa.png')
bg=Image.new('RGBA',(128,32),(90,90,120,255));bg.alpha_composite(Image.open('/home/fezjo/Games/wurmiemania-rust/game/assets/custom/volume_sa.png'))
b2=Image.new('RGBA',(80,32),(90,90,120,255));b2.alpha_composite(Image.open(REF+'bonus_sa.png'))
s=Image.new('RGBA',(128,64),(0,0,0,255));s.paste(b2,(0,0));s.paste(bg,(0,32))
s.resize((128*6,64*6),Image.NEAREST).save('vol_cmp.png')
