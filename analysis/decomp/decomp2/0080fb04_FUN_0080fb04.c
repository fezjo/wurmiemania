// 0080fb04 FUN_0080fb04 size=122

void FUN_0080fb04(VARIANTARG *param_1,undefined4 param_2,VARIANTARG *param_3)

{
  ushort uVar1;
  DWORD DVar2;
  int iVar3;
  undefined4 unaff_ESI;
  VARIANTARG *local_c;
  
  uVar1 = (param_1->n1).n2.vt;
  local_c = param_3;
  if (uVar1 < 0x14) {
    DVar2 = VariantClear(param_1);
    FUN_0080f7d0(DVar2);
  }
  else if (uVar1 == 0x100) {
    (param_1->n1).n2.vt = 0;
    FUN_00804934(&(param_1->n1).n2.n3.lVal);
  }
  else if (uVar1 == 0x101) {
    (*DAT_008c5810)(param_1);
  }
  else if ((uVar1 & 0x2000) == 0) {
    iVar3 = FUN_00815094(CONCAT22((short)((uint)unaff_ESI >> 0x10),uVar1),&local_c);
    if ((char)iVar3 == '\0') {
      DVar2 = VariantClear(param_1);
      FUN_0080f7d0(DVar2);
    }
    else {
      (**(code **)(*(int *)&(local_c->n1).n2 + 0x24))(local_c,param_1);
    }
  }
  else {
    FUN_0080f988(param_1,param_2,param_3);
  }
  return;
}

