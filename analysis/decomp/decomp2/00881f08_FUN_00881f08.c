// 00881f08 FUN_00881f08 size=131

void FUN_00881f08(int param_1,int param_2,int param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  if (param_2 < 1) {
    param_2 = 1;
  }
  if (param_3 < 1) {
    param_3 = 1;
  }
  *(int *)(param_1 + 0x104) = param_2;
  *(int *)(param_1 + 0x108) = param_3;
  if (*(int **)(param_1 + 0x20) == (int *)0x0) {
    return;
  }
  puStack_c = (undefined1 *)0x881f44;
  local_8 = param_1;
  FUN_0086e0fc(*(int **)(param_1 + 0x20));
  puStack_10 = &LAB_00881f88;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  glViewport();
  *in_FS_OFFSET = 0;
  FUN_0086e210(*(int **)(local_8 + 0x20));
  return;
}

