// 00810490 FUN_00810490 size=84

void FUN_00810490(VARIANTARG *param_1)

{
  VARIANTARG *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_28;
  undefined1 *puStackY_24;
  VARIANTARG *pVVar1;
  undefined1 local_18 [16];
  uint local_8;
  
  pVVar1 = (VARIANTARG *)(local_18 + 0x14);
  puStackY_24 = (undefined1 *)0x8104a2;
  VariantInit((VARIANTARG *)local_18);
  puStackY_24 = &LAB_008104e4;
  uStackY_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_28;
  FUN_0080fea8((VARIANTARG *)local_18,param_1,extraout_ECX);
  (*DAT_008c5814)(local_18);
  local_8 = FUN_00810538((VARIANTARG *)local_18);
  *in_FS_OFFSET = uStackY_28;
  puStackY_24 = (undefined1 *)0x8104e3;
  FUN_0080fb80((VARIANTARG *)local_18,uStackY_28,pVVar1);
  return;
}

