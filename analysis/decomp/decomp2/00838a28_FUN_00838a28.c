// 00838a28 FUN_00838a28 size=151

void FUN_00838a28(void)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int *local_14;
  int local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x838a38;
  local_c = (undefined4 *)FUN_00819724(DAT_008c5b8c);
  puStack_1c = &LAB_00838ad8;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (-1 < local_c[2] + -1) {
    local_8 = 0;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    local_10 = local_c[2];
    do {
      puStack_24 = (undefined1 *)0x838a6a;
      local_14 = (int *)FUN_00819334(local_c,local_8);
      puStack_24 = (undefined1 *)0x838a75;
      cVar1 = FUN_00825b84((int)local_14);
      if (cVar1 != '\0') {
        puStack_28 = &LAB_00838ab1;
        uStack_2c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_2c;
        puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00838c64(local_14);
        FUN_008043fc();
        puStack_24 = (undefined1 *)0x838a99;
        FUN_008043fc();
        return;
      }
      local_8 = local_8 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x838adf;
  puStack_1c = (undefined1 *)0x838ad7;
  FUN_00819788(DAT_008c5b8c);
  return;
}

