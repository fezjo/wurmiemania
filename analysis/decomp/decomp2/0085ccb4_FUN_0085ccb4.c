// 0085ccb4 FUN_0085ccb4 size=129

/* WARNING: Removing unreachable block (ram,0x0085ccf8) */

undefined4 FUN_0085ccb4(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (*(char *)(param_1 + 0x3c) != '\0') {
    if ((*(char *)(param_1 + 0x3c) == '\0') || (*(int *)(param_1 + 0x44) != -1)) {
      if (*(int *)(*(int *)(param_1 + 0x4c) + 0x90) != 0) {
        (**(code **)(**(int **)(*(int *)(param_1 + 0x4c) + 0x90) + 0x24))();
      }
      if ((*(int *)(*(int *)(param_1 + 0x50) + 0x90) == 0) ||
         (piVar1 = *(int **)(*(int *)(param_1 + 0x50) + 0x90), (**(code **)(*piVar1 + 0x24))(),
         ((uint)piVar1 & 1) == 0)) {
        *(undefined1 *)(param_1 + 0x3c) = 0;
      }
      else {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}

