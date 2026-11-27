// 0083c87c FUN_0083c87c size=64

void FUN_0083c87c(int *param_1,int *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x83c88e;
  FUN_0083d120((int)param_1);
  puStack_14 = &LAB_0083c8bc;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_008394f8(param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0083c8c3;
  puStack_14 = (undefined1 *)0x83c8bb;
  FUN_0083d128((int)param_1);
  return;
}

