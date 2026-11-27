// 00850b70 FUN_00850b70 size=55

void FUN_00850b70(int param_1)

{
  undefined4 uVar1;
  
  if (*(char *)(param_1 + 0x18) == '\0') {
    uVar1 = FUN_00850d28(param_1);
    if ((char)uVar1 != '\0') {
      uVar1 = FUN_0083a714(*(int *)(param_1 + 4));
      if ((char)uVar1 == '\0') {
        FUN_00851278(param_1,0);
      }
      else {
        FUN_00851278(param_1,*(int *)(param_1 + 0x10));
      }
    }
  }
  return;
}

