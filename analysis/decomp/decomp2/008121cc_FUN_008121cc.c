// 008121cc FUN_008121cc size=85

void FUN_008121cc(VARIANTARG *param_1)

{
  VARIANTARG *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStackY_2c;
  undefined1 *puStackY_28;
  VARIANTARG *pVVar1;
  undefined1 local_1c [16];
  double local_c;
  
  pVVar1 = (VARIANTARG *)(local_1c + 0x18);
  puStackY_28 = (undefined1 *)0x8121de;
  VariantInit((VARIANTARG *)local_1c);
  puStackY_28 = &LAB_00812221;
  uStackY_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_2c;
  FUN_0080fea8((VARIANTARG *)local_1c,param_1,extraout_ECX);
  (*DAT_008c5814)(local_1c);
  FUN_0081227c((VARIANTARG *)local_1c,extraout_EDX,extraout_ECX_00);
  local_c = (double)in_ST0;
  *in_FS_OFFSET = uStackY_2c;
  puStackY_28 = (undefined1 *)0x812220;
  FUN_0080fb80((VARIANTARG *)local_1c,uStackY_2c,pVVar1);
  return;
}

