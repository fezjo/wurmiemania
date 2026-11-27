// 0086fc60 FUN_0086fc60 size=49

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0086fc60(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_0086fc91;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c86d0 = _DAT_008c86d0 + 1;
  if (_DAT_008c86d0 == 0) {
    FUN_00803b84(DAT_008c86d4);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

