// 008c0358 FUN_008c0358 size=70

void FUN_008c0358(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_008c039e;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if ((DAT_008c8a38 != '\0') && (0 < DAT_0092d11c)) {
    FUN_008bfda8();
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_008c03a5;
  puStack_18 = (undefined1 *)0x8c039d;
  FUN_00804934(&local_8);
  return;
}

