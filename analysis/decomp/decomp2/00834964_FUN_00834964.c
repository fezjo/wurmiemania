// 00834964 FUN_00834964 size=98

void FUN_00834964(int param_1,undefined4 param_2,int param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_008349c6;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_3;
  if (DAT_008c5b28 != (int *)0x0) {
    FUN_0083439c(param_1,param_3,&local_c);
    (**(code **)(*DAT_008c5b28 + 0x14))(DAT_008c5b28,param_2,local_c);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_008349cd;
  puStack_20 = (undefined1 *)0x8349c5;
  FUN_00804934(&local_c);
  return;
}

