// 0080fdfc FUN_0080fdfc size=171

void FUN_0080fdfc(VARIANTARG *param_1,VARIANTARG *param_2,VARIANTARG *param_3)

{
  ushort uVar1;
  DWORD DVar2;
  int iVar3;
  undefined4 unaff_EDI;
  VARIANTARG *local_10;
  
  local_10 = param_3;
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  uVar1 = (param_2->n1).n2.vt;
  if (uVar1 < 0x14) {
    DVar2 = VariantCopy(param_1,param_2);
    FUN_0080f7d0(DVar2);
  }
  else if (uVar1 == 0x100) {
    (param_1->n1).n2.vt = 0x100;
    (param_1->n1).n2.n3.lVal = 0;
    FUN_00804988(&(param_1->n1).n2.n3.lVal,(param_2->n1).n2.n3.punkVal);
  }
  else if (uVar1 == 0x101) {
    (param_1->n1).n2.vt = 0x101;
    (param_1->n1).n2.n3.lVal = (param_2->n1).n2.n3.lVal;
    (*DAT_008c5818)(param_1);
  }
  else if ((uVar1 & 0x2000) == 0) {
    iVar3 = FUN_00815094(CONCAT22((short)((uint)unaff_EDI >> 0x10),uVar1),&local_10);
    if ((char)iVar3 == '\0') {
      DVar2 = VariantCopy(param_1,param_2);
      FUN_0080f7d0(DVar2);
    }
    else {
      (**(code **)(*(int *)&(local_10->n1).n2 + 0x28))(local_10,param_1,param_2,0);
    }
  }
  else {
    FUN_0080fc28(param_1,param_2,&LAB_0080fdf4);
  }
  return;
}

