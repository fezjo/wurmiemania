// 00834e3c FUN_00834e3c size=110

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00834e3c(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_00834eaa;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_008c5b30 = _DAT_008c5b30 + 1;
  if (_DAT_008c5b30 == 0) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (*(int *)(DAT_008c5b34 + 0x1c) != 0) {
      FUN_0083446c(DAT_008c5b34);
      puVar1 = uStack_8;
    }
    uStack_8 = puVar1;
    FUN_008062d4(&DAT_008c5b38);
    FUN_008062d4(&DAT_008c5b28);
    FUN_008062d4(&DAT_008c5b38);
    FUN_00804934(&DAT_008c5b2c);
    FUN_008062d4(&DAT_008c5b28);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

