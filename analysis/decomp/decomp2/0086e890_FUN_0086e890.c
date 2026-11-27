// 0086e890 FUN_0086e890 size=57

void FUN_0086e890(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = (undefined1 *)0x86e89f;
  local_8 = param_1;
  FUN_0086e6ec(param_1);
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  *(int *)(local_8 + 0x10) = *(int *)(local_8 + 0x10) + 1;
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_0086e8d0;
  uStack_10 = 0x86e8c8;
  FUN_0086e6f8(local_8);
  return;
}

