// 00883e28 FUN_00883e28 size=59

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00883e28(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_00883e63;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c8730 = _DAT_008c8730 + 1;
  if (_DAT_008c8730 == 0) {
    FUN_0080de98(&DAT_008c8744);
    FUN_0080de98(&DAT_008c8740);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

