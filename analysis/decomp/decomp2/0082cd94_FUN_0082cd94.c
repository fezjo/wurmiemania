// 0082cd94 FUN_0082cd94 size=37

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0082cd94(void)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_10 [12];
  
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_10;
  _DAT_008c592c = _DAT_008c592c + 1;
  *in_FS_OFFSET = uVar1;
  return;
}

