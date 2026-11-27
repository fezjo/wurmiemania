// 0085b564 FUN_0085b564 size=50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0085b564(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_0085b596;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c76cc = _DAT_008c76cc + 1;
  if (_DAT_008c76cc == 0) {
    FreeLibrary(DAT_008c76c4);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

