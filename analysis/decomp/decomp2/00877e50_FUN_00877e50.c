// 00877e50 FUN_00877e50 size=66

void FUN_00877e50(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = *(int **)(param_1 + 4);
  if (piVar1 != (int *)0x0) {
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0087a1f8);
    if ((char)uVar2 == '\0') {
      uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008738fc);
      if ((char)uVar2 != '\0') {
        FUN_008784f4((int)piVar1);
      }
    }
    else {
      (**(code **)(*piVar1 + 0x34))(piVar1,param_1);
    }
  }
  return;
}

