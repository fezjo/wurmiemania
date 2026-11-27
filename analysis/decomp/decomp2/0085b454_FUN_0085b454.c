// 0085b454 FUN_0085b454 size=50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0085b454(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_0085b486;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c76c0 = _DAT_008c76c0 + 1;
  if (_DAT_008c76c0 == 0) {
    FreeLibrary(DAT_008c5c6c);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

