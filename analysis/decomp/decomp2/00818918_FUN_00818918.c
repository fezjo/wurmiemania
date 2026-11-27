// 00818918 FUN_00818918 size=66

void FUN_00818918(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined4 uStack_c;
  
  uStack_c = (undefined1 *)0x818928;
  FUN_00818444(DAT_008c585c);
  puStack_10 = &LAB_0081895a;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  uStack_c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_008184ac(DAT_008c585c,param_1);
  *in_FS_OFFSET = uStack_14;
  uStack_c = &LAB_00818961;
  puStack_10 = (undefined1 *)0x818959;
  FUN_008184fc(DAT_008c585c);
  return;
}

