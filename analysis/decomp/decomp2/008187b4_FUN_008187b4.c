// 008187b4 FUN_008187b4 size=70

void FUN_008187b4(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x8187c5;
  FUN_00818444(DAT_008c585c);
  puStack_14 = &LAB_008187fa;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_008182a8(DAT_008c585c,param_1);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00818801;
  puStack_14 = (undefined1 *)0x8187f9;
  FUN_008184fc(DAT_008c585c);
  return;
}

