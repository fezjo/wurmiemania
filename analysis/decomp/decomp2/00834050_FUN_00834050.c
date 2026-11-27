// 00834050 FUN_00834050 size=37

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00834050(void)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_10 [12];
  
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_10;
  _DAT_008c5b20 = _DAT_008c5b20 + 1;
  *in_FS_OFFSET = uVar1;
  return;
}

