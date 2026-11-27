// 0082d43c FUN_0082d43c size=63

void FUN_0082d43c(int param_1)

{
  int iVar1;
  
  while( true ) {
    iVar1 = (*(undefined4 **)(param_1 + 0x10))[2];
    if (iVar1 < 1) break;
    iVar1 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x10),iVar1 + -1);
    (**(code **)(**(int **)(iVar1 + 4) + 0x2c))();
  }
  (**(code **)(**(int **)(param_1 + 0x10) + 8))();
  (**(code **)(**(int **)(param_1 + 0x14) + 8))();
  (**(code **)(**(int **)(param_1 + 0x18) + 8))();
  return;
}

