// 00811548 FUN_00811548 size=84

void FUN_00811548(VARIANTARG *param_1)

{
  uint uVar1;
  VARIANTARG *extraout_ECX;
  uint extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_28;
  undefined1 *puStackY_24;
  VARIANTARG *pVVar2;
  undefined1 local_15 [16];
  undefined1 local_5;
  
  pVVar2 = (VARIANTARG *)(local_15 + 0x11);
  puStackY_24 = (undefined1 *)0x81155a;
  VariantInit((VARIANTARG *)local_15);
  puStackY_24 = &LAB_0081159c;
  uStackY_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_28;
  FUN_0080fea8((VARIANTARG *)local_15,param_1,extraout_ECX);
  (*DAT_008c5814)(local_15);
  uVar1 = FUN_008115f8((VARIANTARG *)local_15,extraout_EDX,extraout_ECX_00);
  local_5 = (undefined1)uVar1;
  *in_FS_OFFSET = uStackY_28;
  puStackY_24 = (undefined1 *)0x81159b;
  FUN_0080fb80((VARIANTARG *)local_15,uStackY_28,pVVar2);
  return;
}

