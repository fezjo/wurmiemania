// 00813b20 FUN_00813b20 size=106

void FUN_00813b20(int *param_1,VARIANTARG *param_2)

{
  undefined2 extraout_var;
  VARIANTARG *extraout_ECX;
  undefined2 extraout_var_00;
  VARIANTARG *pVVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_28;
  undefined1 *puStackY_24;
  _union_2683 local_14;
  
  pVVar1 = (VARIANTARG *)((int)register0x00000010 + -4);
  puStackY_24 = (undefined1 *)0x813b35;
  VariantInit((VARIANTARG *)&local_14.n2);
  puStackY_24 = &LAB_00813b8a;
  uStackY_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_28;
  FUN_0080fea8((VARIANTARG *)&local_14.n2,param_2,extraout_ECX);
  (*DAT_008c5814)(&local_14);
  if (local_14.n2.vt != 0xd) {
    FUN_0080f348(CONCAT22(extraout_var,0x101),CONCAT22(extraout_var_00,0xd));
  }
  FUN_008062ec(param_1,(int *)local_14._8_4_);
  *in_FS_OFFSET = uStackY_28;
  puStackY_24 = (undefined1 *)0x813b89;
  FUN_0080fb80((VARIANTARG *)&local_14.n2,uStackY_28,pVVar1);
  return;
}

