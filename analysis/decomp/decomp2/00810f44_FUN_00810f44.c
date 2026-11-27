// 00810f44 FUN_00810f44 size=87

void FUN_00810f44(VARIANTARG *param_1)

{
  VARIANTARG *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_2c;
  undefined1 *puStackY_28;
  VARIANTARG *pVVar1;
  undefined1 local_1c [16];
  uint local_c;
  
  pVVar1 = (VARIANTARG *)(local_1c + 0x18);
  puStackY_28 = (undefined1 *)0x810f56;
  VariantInit((VARIANTARG *)local_1c);
  puStackY_28 = &LAB_00810f9b;
  uStackY_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_2c;
  FUN_0080fea8((VARIANTARG *)local_1c,param_1,extraout_ECX);
  (*DAT_008c5814)(local_1c);
  local_c = FUN_00810ffc((VARIANTARG *)local_1c);
  *in_FS_OFFSET = uStackY_2c;
  puStackY_28 = (undefined1 *)0x810f9a;
  FUN_0080fb80((VARIANTARG *)local_1c,uStackY_2c,pVVar1);
  return;
}

