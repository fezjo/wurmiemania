// 0084cf98 FUN_0084cf98 size=28

bool FUN_0084cf98(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_0084cef8(param_1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x44))();
  }
  return piVar1 != (int *)0x0;
}

