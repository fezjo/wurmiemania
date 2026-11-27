// 0084bd58 FUN_0084bd58 size=175

void FUN_0084bd58(int param_1)

{
  char cVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0x39) == '\0') {
    return;
  }
  if (((*(int *)(param_1 + 0x44) == 0) && (*(char *)(param_1 + 0xa8) != '\0')) ||
     ((*(int **)(param_1 + 0x44) != (int *)0x0 &&
      ((cVar1 = (**(code **)(**(int **)(param_1 + 0x44) + 0x78))(), cVar1 == '\0' &&
       (*(char *)(param_1 + 0xa8) != '\0')))))) {
    FUN_0084b97c(param_1,*(byte *)(param_1 + 0x38) ^ 1);
  }
  if (((*(short *)(param_1 + 0x8a) != 0) && (iVar2 = FUN_0084ba8c(param_1), iVar2 != 0)) &&
     (iVar2 = FUN_0084ba8c(param_1), *(int *)(iVar2 + 0x40) != *(int *)(param_1 + 0x88))) {
    (**(code **)(param_1 + 0x88))(*(undefined4 *)(param_1 + 0x8c),param_1);
    return;
  }
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) && (*(int *)(param_1 + 0x44) != 0)) {
    (**(code **)(**(int **)(param_1 + 0x44) + 0x18))(*(int **)(param_1 + 0x44),param_1);
  }
  else if (*(short *)(param_1 + 0x8a) != 0) {
    (**(code **)(param_1 + 0x88))(*(undefined4 *)(param_1 + 0x8c),param_1);
  }
  return;
}

