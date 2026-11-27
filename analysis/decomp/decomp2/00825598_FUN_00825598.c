// 00825598 FUN_00825598 size=69

void FUN_00825598(int *param_1,byte *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x8255aa;
  FUN_008249cc((int)param_1);
  puStack_14 = &LAB_008255dd;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0082434c(DAT_008c58e0,param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_008255e4;
  puStack_14 = (undefined1 *)0x8255dc;
  FUN_008249dc((int)param_1);
  return;
}

