// 0088f3a0 FUN_0088f3a0 size=69

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088f3a0(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_0088f3e5;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c8780 = _DAT_008c8780 + 1;
  if (_DAT_008c8780 == 0) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (DAT_008c3aa0 != 0) {
      FUN_0088f394();
      puVar1 = uStack_8;
    }
    uStack_8 = puVar1;
    FUN_00805c28(&DAT_008c877c,(int)PTR_DAT_0088ef04);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

