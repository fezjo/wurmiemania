// 0085cc44 FUN_0085cc44 size=111

void FUN_0085cc44(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_0085c874(param_1);
  if ((char)uVar1 != '\0') {
    FUN_0085c898(param_1);
    FUN_0085ccb4(param_1);
    if (*(int *)(*(int *)(param_1 + 0x4c) + 0x90) != 0) {
      (**(code **)(**(int **)(*(int *)(param_1 + 0x4c) + 0x90) + 0x18))();
    }
    if (*(int *)(*(int *)(param_1 + 0x50) + 0x90) != 0) {
      (**(code **)(**(int **)(*(int *)(param_1 + 0x50) + 0x90) + 0x18))();
    }
  }
  return;
}

