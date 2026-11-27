// 0085a1a8 FUN_0085a1a8 size=38

bool FUN_0085a1a8(int param_1)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if (*(int *)(param_1 + 0x4c) == 0) {
    piVar1 = FUN_008062d4((int *)(param_1 + 0x4c));
    FUN_0082d214(piVar1,extraout_EDX,extraout_ECX);
  }
  return *(int *)(param_1 + 0x4c) != 0;
}

