// 0084d508 FUN_0084d508 size=116

void FUN_0084d508(int *param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined1 local_a;
  char local_9;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if (PTR_DAT_008c4104[0xd] == '\0') {
    return;
  }
  local_9 = (char)param_1[0xc];
  local_a = *(undefined1 *)((int)param_1 + 0x41);
  puStack_14 = &LAB_0084d578;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  local_8 = param_1;
  if (local_9 == '\0') {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0084da18(param_1,'\x01');
  }
  else {
    FUN_0084da18(param_1,'\0');
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = (undefined1 *)0x84d57f;
  puStack_14 = (undefined1 *)0x84d56e;
  FUN_0084da18(local_8,local_9);
  *(undefined1 *)((int)local_8 + 0x41) = local_a;
  return;
}

