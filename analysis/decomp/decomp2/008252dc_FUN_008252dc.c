// 008252dc FUN_008252dc size=69

void FUN_008252dc(int *param_1,byte *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x8252ee;
  FUN_008249cc((int)param_1);
  puStack_14 = &LAB_00825321;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0082434c(DAT_008c58dc,param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00825328;
  puStack_14 = (undefined1 *)0x825320;
  FUN_008249dc((int)param_1);
  return;
}

