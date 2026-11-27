// 0085cf7c FUN_0085cf7c size=114

void FUN_0085cf7c(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)0x85cf8b;
  local_8 = param_1;
  FUN_00806348(param_1);
  puStack_10 = &LAB_0085cfee;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  if (local_8 != (int *)0x0) {
    puStack_c = (undefined1 *)((int)register0x00000010 + -4);
    iVar1 = (**(code **)(*local_8 + 0x1c))();
    if ((iVar1 == -0x7ff8ffe2) || (iVar1 == -0x7ff8fff4)) {
      FUN_0085d9c4(*(int *)(*(int *)(*(int *)(param_4 + -4) + 4) + 0x6c));
      (**(code **)(*local_8 + 0x1c))();
    }
  }
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_0085cff5;
  puStack_10 = (undefined1 *)0x85cfed;
  FUN_008062d4(&local_8);
  return;
}

