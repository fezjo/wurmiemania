// 008189b8 FUN_008189b8 size=78

void FUN_008189b8(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x8189c9;
  FUN_00818444(DAT_008c585c);
  puStack_14 = &LAB_00818a06;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00818148(DAT_008c585c,param_1);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00818a0d;
  puStack_14 = (undefined1 *)0x818a05;
  FUN_008184fc(DAT_008c585c);
  return;
}

