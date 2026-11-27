// 00859cd4 FUN_00859cd4 size=88

void FUN_00859cd4(int param_1,undefined4 param_2)

{
  bool bVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_00859d2c;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  bVar1 = FUN_0085a1a8(param_1);
  if (bVar1) {
    FUN_0085a9f4(param_1,&local_8);
    (**(code **)(**(int **)(param_1 + 0x4c) + 0x10))(*(int **)(param_1 + 0x4c),param_2,local_8);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00859d33;
  puStack_1c = (undefined1 *)0x859d2b;
  FUN_00804934(&local_8);
  return;
}

