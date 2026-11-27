// 00813494 FUN_00813494 size=86

void FUN_00813494(VARIANTARG *param_1,BSTR *param_2)

{
  VARIANTARG *extraout_ECX;
  VARIANTARG *pVVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_28;
  undefined1 *puStackY_24;
  VARIANTARG local_14;
  
  pVVar1 = (VARIANTARG *)((int)register0x00000010 + -4);
  puStackY_24 = (undefined1 *)0x8134a9;
  VariantInit(&local_14);
  puStackY_24 = &LAB_008134ea;
  uStackY_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_28;
  FUN_0080fea8(&local_14,param_1,extraout_ECX);
  (*DAT_008c5814)(&local_14);
  FUN_008135c0(param_2,&local_14);
  *in_FS_OFFSET = uStackY_28;
  puStackY_24 = (undefined1 *)0x8134e9;
  FUN_0080fb80(&local_14,uStackY_28,pVVar1);
  return;
}

