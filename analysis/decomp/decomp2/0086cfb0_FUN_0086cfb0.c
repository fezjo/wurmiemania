// 0086cfb0 FUN_0086cfb0 size=72

void FUN_0086cfb0(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  if (param_1[3] == 0) {
    iVar1 = FUN_00803d80(param_1,param_2,param_3);
    if (iVar1 != 0) {
      piVar2 = (int *)FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
      uVar3 = FUN_00803d10(piVar2,(int)PTR_PTR_0086c34c);
      if ((char)uVar3 != '\0') {
        piVar2 = (int *)FUN_00803d80(param_1,extraout_EDX_00,extraout_ECX_00);
        (**(code **)(*piVar2 + 0x34))(piVar2,param_1);
      }
    }
  }
  return;
}

