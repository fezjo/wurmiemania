// 008344a8 FUN_008344a8 size=103

void FUN_008344a8(int param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_0083450f;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if (DAT_008c5b28 != (int *)0x0) {
    FUN_0083439c(param_1,0,&local_8);
    (**(code **)(*DAT_008c5b28 + 0xc))(DAT_008c5b28,param_2,local_8);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00834516;
  puStack_18 = (undefined1 *)0x83450e;
  FUN_00804934(&local_8);
  return;
}

