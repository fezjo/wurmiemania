// 0082ec50 FUN_0082ec50 size=72

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0082ec50(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_0082ec98;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c5a34 = _DAT_008c5a34 + 1;
  if (_DAT_008c5a34 == 0) {
    while (0 < DAT_008c5a3c) {
      FUN_0082e304();
    }
    FUN_00803b84(DAT_008c5a40);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

