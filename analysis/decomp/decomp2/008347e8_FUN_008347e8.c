// 008347e8 FUN_008347e8 size=88

void FUN_008347e8(int param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_00834840;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_008c5b28 != (int *)0x0) {
    FUN_0083439c(param_1,0,&local_8);
    (**(code **)(*DAT_008c5b28 + 0x10))(DAT_008c5b28,param_2,local_8);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00834847;
  puStack_1c = (undefined1 *)0x83483f;
  FUN_00804934(&local_8);
  return;
}

