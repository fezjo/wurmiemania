// 00892498 FUN_00892498 size=35

void FUN_00892498(int param_1,char param_2)

{
  int *piVar1;
  
  if (param_2 != *(char *)(param_1 + 0x3d)) {
    *(char *)(param_1 + 0x3d) = param_2;
    if (*(int *)(param_1 + 4) != 0) {
      piVar1 = *(int **)(*(int *)(param_1 + 4) + 0x18);
      (**(code **)(*piVar1 + 0x40))(piVar1,param_1,*(undefined1 *)(param_1 + 0x3d));
    }
  }
  return;
}

