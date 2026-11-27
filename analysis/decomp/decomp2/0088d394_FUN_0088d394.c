// 0088d394 FUN_0088d394 size=42

void FUN_0088d394(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  piVar1 = *(int **)(param_1 + 0x18);
  if (piVar1 != (int *)0x0) {
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0087a1f8);
    if ((char)uVar2 != '\0') {
      FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
    }
  }
  return;
}

