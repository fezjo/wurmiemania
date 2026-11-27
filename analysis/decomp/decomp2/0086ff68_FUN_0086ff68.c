// 0086ff68 FUN_0086ff68 size=37

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0086ff68(void)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_10 [12];
  
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_10;
  _DAT_008c86e0 = _DAT_008c86e0 + 1;
  *in_FS_OFFSET = uVar1;
  return;
}

