// 00859c6c FUN_00859c6c size=88

void FUN_00859c6c(int param_1,undefined4 param_2)

{
  bool bVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_00859cc4;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  bVar1 = FUN_0085a1a8(param_1);
  if (bVar1) {
    FUN_0085a9f4(param_1,&local_8);
    (**(code **)(**(int **)(param_1 + 0x4c) + 0xc))(*(int **)(param_1 + 0x4c),param_2,local_8);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00859ccb;
  puStack_1c = (undefined1 *)0x859cc3;
  FUN_00804934(&local_8);
  return;
}

