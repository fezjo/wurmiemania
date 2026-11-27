// 00804bbc FUN_00804bbc size=16

void FUN_00804bbc(int *param_1,LPCWSTR param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_2 != (LPCWSTR)0x0) {
    uVar1 = *(uint *)(param_2 + -2) >> 1;
  }
  FUN_00804a90(param_1,param_2,uVar1);
  return;
}

