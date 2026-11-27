// 0080feec FUN_0080feec size=92

void FUN_0080feec(VARIANTARG *param_1,VARIANTARG *param_2,ushort param_3)

{
  VARIANTARG *extraout_ECX;
  VARIANTARG *pVVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_2c;
  undefined1 *puStackY_28;
  VARIANTARG local_14;
  
  pVVar1 = (VARIANTARG *)((int)register0x00000010 + -4);
  puStackY_28 = (undefined1 *)0x80ff04;
  VariantInit(&local_14);
  puStackY_28 = &LAB_0080ff48;
  uStackY_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_2c;
  FUN_0080fea8(&local_14,param_2,extraout_ECX);
  (*DAT_008c5814)(&local_14);
  FUN_00810174(param_1,&local_14,(VARIANTARG *)(uint)param_3);
  *in_FS_OFFSET = uStackY_2c;
  puStackY_28 = (undefined1 *)0x80ff47;
  FUN_0080fb80(&local_14,uStackY_2c,pVVar1);
  return;
}

