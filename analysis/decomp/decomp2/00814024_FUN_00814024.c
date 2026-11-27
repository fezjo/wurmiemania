// 00814024 FUN_00814024 size=188

void FUN_00814024(VARIANTARG *param_1,VARIANTARG *param_2,int param_3)

{
  VARIANTARG *extraout_ECX;
  VARIANTARG *extraout_ECX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_4c;
  undefined1 *puStackY_48;
  VARIANTARG *pVVar1;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  VARIANTARG *pVVar2;
  VARIANTARG local_25;
  undefined1 local_15 [16];
  undefined1 local_5;
  
  pVVar2 = (VARIANTARG *)(local_15 + 0x11);
  pVVar1 = (VARIANTARG *)(local_15 + 0x11);
  puStack_3c = (undefined1 *)0x81403c;
  VariantInit((VARIANTARG *)local_15);
  puStack_3c = &LAB_008140e7;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  FUN_0080fea8((VARIANTARG *)local_15,param_1,extraout_ECX);
  if ((param_1->n1).n2.vt == 0x101) {
    (*DAT_008c5814)(local_15);
  }
  if ((param_2->n1).n2.vt == 0x101) {
    puStackY_48 = (undefined1 *)0x814074;
    VariantInit(&local_25);
    puStackY_48 = &LAB_008140bb;
    uStackY_4c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStackY_4c;
    FUN_0080fea8(&local_25,param_2,extraout_ECX_00);
    (*DAT_008c5814)(&local_25);
    local_5 = FUN_008148d8((VARIANTARG *)local_15,&local_25,param_3);
    *in_FS_OFFSET = uStackY_4c;
    puStackY_48 = (undefined1 *)0x8140ba;
    FUN_0080fb80(&local_25,uStackY_4c,pVVar1);
    return;
  }
  local_5 = FUN_008148d8((VARIANTARG *)local_15,param_2,param_3);
  *in_FS_OFFSET = uStack_40;
  puStack_3c = (undefined1 *)0x8140e6;
  FUN_0080fb80((VARIANTARG *)local_15,uStack_40,pVVar2);
  return;
}

