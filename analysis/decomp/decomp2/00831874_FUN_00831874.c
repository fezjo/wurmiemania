// 00831874 FUN_00831874 size=111

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00831874(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_008318e3;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c5b08 = _DAT_008c5b08 + 1;
  if (_DAT_008c5b08 == 0) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (DAT_008c5b0c != (HMODULE)0x0) {
      FreeLibrary(DAT_008c5b0c);
      puVar1 = uStack_8;
    }
    uStack_8 = puVar1;
    if (DAT_008c5b10 != (HMODULE)0x0) {
      FreeLibrary(DAT_008c5b10);
    }
    FUN_0080539c(0x8c2a7c,(int)PTR_DAT_008317d4);
    FUN_0080539c(0x8c2a70,(int)PTR_DAT_008317d4);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

