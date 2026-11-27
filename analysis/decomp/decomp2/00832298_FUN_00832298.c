// 00832298 FUN_00832298 size=26

void FUN_00832298(int param_1)

{
  undefined4 uVar1;
  
  if (*(char *)(param_1 + 6) != '\0') {
    FUN_00831c28(param_1);
  }
  uVar1 = FUN_0082ec28();
  *(char *)(param_1 + 6) = (char)uVar1;
  return;
}

