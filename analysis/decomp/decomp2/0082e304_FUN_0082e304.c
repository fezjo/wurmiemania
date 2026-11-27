// 0082e304 FUN_0082e304 size=439

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0082e304(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)0x82e311;
  FUN_0082e2bc(DAT_008c5a40);
  puStack_c = &LAB_0082e4bb;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  if (0 < DAT_008c5a3c) {
    DAT_008c5a3c = DAT_008c5a3c + -1;
  }
  if ((DAT_008c5a38 != (HMODULE)0x0) && (DAT_008c5a3c == 0)) {
    uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
    FreeLibrary(DAT_008c5a38);
    DAT_008c5a38 = (HMODULE)0x0;
    DAT_008c5978 = 0;
    DAT_008c597c = 0;
    _DAT_008c5980 = 0;
    _DAT_008c5984 = 0;
    _DAT_008c5988 = 0;
    _DAT_008c598c = 0;
    _DAT_008c5990 = 0;
    _DAT_008c5994 = 0;
    _DAT_008c5998 = 0;
    _DAT_008c599c = 0;
    _DAT_008c59a0 = 0;
    DAT_008c59a4 = 0;
    _DAT_008c59a8 = 0;
    _DAT_008c59ac = 0;
    DAT_008c59b0 = 0;
    _DAT_008c59b4 = 0;
    _DAT_008c59b8 = 0;
    _DAT_008c59bc = 0;
    _DAT_008c59c0 = 0;
    _DAT_008c59c4 = 0;
    _DAT_008c59c8 = 0;
    _DAT_008c59cc = 0;
    _DAT_008c59d0 = 0;
    _DAT_008c59d4 = 0;
    _DAT_008c59d8 = 0;
    _DAT_008c59dc = 0;
    _DAT_008c59e0 = 0;
    _DAT_008c59e4 = 0;
    _DAT_008c59e8 = 0;
    _DAT_008c59ec = 0;
    _DAT_008c59f0 = 0;
    _DAT_008c59f4 = 0;
    _DAT_008c59f8 = 0;
    _DAT_008c59fc = 0;
    _DAT_008c5a00 = 0;
    _DAT_008c5a04 = 0;
    DAT_008c5a08 = 0;
    DAT_008c5a0c = 0;
    _DAT_008c5a10 = 0;
    _DAT_008c5a14 = 0;
    _DAT_008c5a18 = 0;
    _DAT_008c5a1c = 0;
    _DAT_008c5a20 = 0;
    _DAT_008c5a24 = 0;
    _DAT_008c5a28 = 0;
    DAT_008c5a2c = 0;
    _DAT_008c5a30 = 0;
  }
  *in_FS_OFFSET = uStack_10;
  uStack_8 = &LAB_0082e4c2;
  puStack_c = (undefined1 *)0x82e4ba;
  FUN_0082e2c4(DAT_008c5a40);
  return;
}

