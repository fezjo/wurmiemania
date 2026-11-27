// 00819b00 FUN_00819b00 size=62

void FUN_00819b00(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  FUN_00803dd8();
  iVar1 = FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  if (iVar1 != 0) {
    piVar2 = (int *)FUN_00803d80(param_1,extraout_EDX_00,extraout_ECX_00);
    piVar3 = FUN_008062d4(param_1 + 1);
    FUN_00803c38(piVar2,(int *)&DAT_00819b40,piVar3);
  }
  return;
}

