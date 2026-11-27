// 00877e94 FUN_00877e94 size=68

void FUN_00877e94(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  piVar1 = *(int **)(param_1 + 4);
  if (piVar1 != (int *)0x0) {
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0087a1f8);
    if ((char)uVar2 == '\0') {
      uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008738fc);
      if ((char)uVar2 != '\0') {
        FUN_00878648((int)piVar1);
      }
    }
    else {
      FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
    }
  }
  return;
}

