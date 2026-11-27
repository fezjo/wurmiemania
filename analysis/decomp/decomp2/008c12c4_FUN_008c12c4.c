// 008c12c4 FUN_008c12c4 size=142

void FUN_008c12c4(uint *param_1)

{
  undefined4 *in_FS_OFFSET;
  bool bVar1;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x8c12d5;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_1c = &LAB_008c1352;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  bVar1 = true;
  local_14 = 0;
  local_10 = 0;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00804d40(local_8,(uint *)&DAT_008c1368);
  if (bVar1) {
    local_14 = 0;
    local_10 = 0xc0140000;
  }
  FUN_00804d40(local_8,(uint *)&DAT_008c1374);
  if (bVar1) {
    local_14 = 0;
    local_10 = 0xc0100000;
  }
  FUN_00804d40(local_8,(uint *)&DAT_008c1380);
  if (bVar1) {
    local_14 = 0;
    local_10 = 0x40080000;
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_008c1359;
  puStack_1c = (undefined1 *)0x8c1351;
  FUN_00804934(&local_8);
  return;
}

