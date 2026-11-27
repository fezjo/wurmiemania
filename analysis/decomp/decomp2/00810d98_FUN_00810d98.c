// 00810d98 FUN_00810d98 size=171

uint FUN_00810d98(VARIANTARG *param_1)

{
  int iVar1;
  DWORD DVar2;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  uint uStackY_30;
  VARIANTARG local_14;
  
  VariantInit(&local_14);
  uStackY_30 = 3;
  iVar1 = (**(code **)PTR_DAT_008c3f9c)();
  if (iVar1 != 0) {
    DVar2 = (**(code **)PTR_DAT_008c3f9c)();
    if (DVar2 == 0) {
      uStackY_30 = FUN_00802b54();
    }
    else if (DVar2 == 0x80020005) {
      uStackY_30 = FUN_008115f8(param_1,extraout_EDX,extraout_ECX);
      uStackY_30 = uStackY_30 & 0x7f;
    }
    else {
      FUN_0080f7dc(DVar2,CONCAT22((short)((uint)extraout_EDX >> 0x10),(param_1->n1).n2.vt),
                   CONCAT22((short)(extraout_ECX >> 0x10),0x14));
      uStackY_30 = 0;
    }
  }
  return uStackY_30;
}

