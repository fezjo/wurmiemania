// 00812db0 FUN_00812db0 size=86

void FUN_00812db0(VARIANTARG *param_1,int *param_2)

{
  VARIANTARG *extraout_ECX;
  VARIANTARG *pVVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_28;
  undefined1 *puStackY_24;
  VARIANTARG local_14;
  
  pVVar1 = (VARIANTARG *)((int)register0x00000010 + -4);
  puStackY_24 = (undefined1 *)0x812dc5;
  VariantInit(&local_14);
  puStackY_24 = &LAB_00812e06;
  uStackY_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_28;
  FUN_0080fea8(&local_14,param_1,extraout_ECX);
  (*DAT_008c5814)(&local_14);
  FUN_00812e98(param_2,&local_14);
  *in_FS_OFFSET = uStackY_28;
  puStackY_24 = (undefined1 *)0x812e05;
  FUN_0080fb80(&local_14,uStackY_28,pVVar1);
  return;
}

