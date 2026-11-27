// 008148d8 FUN_008148d8 size=103

void FUN_008148d8(VARIANTARG *param_1,VARIANTARG *param_2,int param_3)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = (param_1->n1).n2.vt;
  uVar2 = (param_2->n1).n2.vt;
  if ((uVar1 < 0x10f) && (uVar2 < 0x10f)) {
    FUN_0081432c(param_1,param_2,param_3);
    return;
  }
  if (uVar1 == 0x400c) {
    FUN_008148d8((VARIANTARG *)(param_1->n1).n2.n3.punkVal,param_2,param_3);
  }
  else if (uVar2 == 0x400c) {
    FUN_008148d8(param_1,(VARIANTARG *)(param_2->n1).n2.n3.punkVal,param_3);
  }
  else if (((uVar1 & 0xfff) < 0x10f) && ((uVar2 & 0xfff) < 0x10f)) {
    FUN_0081432c(param_1,param_2,param_3);
  }
  else {
    FUN_008144b8(param_1,param_2,param_3);
  }
  return;
}

