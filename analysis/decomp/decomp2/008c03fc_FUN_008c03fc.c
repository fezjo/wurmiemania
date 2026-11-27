// 008c03fc FUN_008c03fc size=95

void FUN_008c03fc(uint *param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)0x8c040d;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_14 = &LAB_008c045b;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (DAT_0090856a != '\0') {
    local_9 = DAT_00908568;
    DAT_00908568 = 1;
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_008c0468(local_8,0);
    DAT_00908568 = local_9;
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_008c0462;
  puStack_14 = (undefined1 *)0x8c045a;
  FUN_00804934(&local_8);
  return;
}

