// 0082225c FUN_0082225c size=30

undefined4 FUN_0082225c(void)

{
  undefined4 uVar1;
  int in_stack_00000004;
  
  if (*(int *)(in_stack_00000004 + 0x20) == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = (**(code **)(**(int **)(in_stack_00000004 + 0x20) + 4))();
  }
  return uVar1;
}

