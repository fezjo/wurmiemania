// 0082819c FUN_0082819c size=21

undefined4 FUN_0082819c(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    uVar1 = (**(code **)(**(int **)(param_1 + 0xc) + 0x2c))();
  }
  return uVar1;
}

