// 00819bb8 FUN_00819bb8 size=134

void FUN_00819bb8(int *param_1,int *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if (param_2 != (int *)0x0) {
    *param_2 = 0;
  }
  FUN_008062d4(param_2);
  if (param_1 != (int *)0x0) {
    piVar1 = (int *)FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
    if (piVar1 == (int *)0x0) {
      uVar2 = FUN_00803d10(param_1,(int)PTR_PTR_00817974);
      if (((char)uVar2 != '\0') && ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
        FUN_008062d4(param_2);
        (**(code **)(*param_1 + 0x28))();
      }
    }
    else {
      uVar2 = FUN_00803d10(param_1,(int)PTR_PTR_00817974);
      if (((char)uVar2 == '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
        piVar3 = FUN_008062d4(param_2);
        FUN_00819bb8(piVar1,piVar3);
      }
    }
  }
  return;
}

