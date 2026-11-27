// 008560fc FUN_008560fc size=115

void FUN_008560fc(int *param_1)

{
  char cVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  char local_9;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = &LAB_00856168;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_9 = '\0';
  local_8 = param_1;
  cVar1 = (**(code **)(*param_1 + 0xe4))();
  if (cVar1 != '\0') {
    local_9 = '\x01';
    FUN_00803d80(local_8,&local_9,extraout_ECX);
  }
  if (local_9 == '\0') {
    local_8[0x93] = 0;
  }
  else if (local_9 == '\x02') {
    FUN_00856230(local_8);
  }
  *in_FS_OFFSET = uStack_24;
  return;
}

