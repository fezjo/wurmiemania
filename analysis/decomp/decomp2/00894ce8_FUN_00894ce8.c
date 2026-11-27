// 00894ce8 FUN_00894ce8 size=37

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00894ce8(void)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_10 [12];
  
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_10;
  _DAT_008c87b0 = _DAT_008c87b0 + 1;
  *in_FS_OFFSET = uVar1;
  return;
}

