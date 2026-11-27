// 00838ae4 FUN_00838ae4 size=151

void FUN_00838ae4(void)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int *local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)0x838af4;
  local_c = (undefined4 *)FUN_00819724(DAT_008c5b8c);
  puStack_18 = &LAB_00838b82;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if (-1 < local_c[2] + -1) {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    local_8 = local_c[2] + -1;
    do {
      puStack_20 = (undefined1 *)0x838b1f;
      local_10 = (int *)FUN_00819334(local_c,local_8);
      puStack_20 = (undefined1 *)0x838b2a;
      cVar1 = FUN_00825b84((int)local_10);
      if (cVar1 != '\0') {
        puStack_24 = &LAB_00838b5a;
        uStack_28 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_28;
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00838c64(local_10);
        *in_FS_OFFSET = uStack_28;
        puStack_20 = (undefined1 *)0x838b61;
        puStack_24 = (undefined1 *)0x838b59;
        FUN_00825be0((int)local_10);
        return;
      }
      local_8 = local_8 + -1;
    } while (local_8 != -1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00838b89;
  puStack_18 = (undefined1 *)0x838b81;
  FUN_00819788(DAT_008c5b8c);
  return;
}

