// 0086c934 FUN_0086c934 size=91

void FUN_0086c934(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
  if ((*(int *)(param_1 + 8) == 0) && (*(int *)(param_1 + 4) != 0)) {
    piVar1 = *(int **)(param_1 + 4);
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0086c1dc);
    if ((char)uVar2 == '\0') {
      uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0086c34c);
      if ((char)uVar2 != '\0') {
        (**(code **)(*piVar1 + 0x34))(piVar1,param_1);
      }
    }
    else {
      (**(code **)(*piVar1 + 0x10))(piVar1,param_1);
    }
    if (*(short *)(param_1 + 0x12) != 0) {
      (**(code **)(param_1 + 0x10))(*(undefined4 *)(param_1 + 0x14),param_1);
    }
  }
  return;
}

