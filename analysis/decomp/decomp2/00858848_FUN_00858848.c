// 00858848 FUN_00858848 size=93

void FUN_00858848(int param_1,int param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_008588a5;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if (*(short *)(param_1 + 0x13a) != 0) {
    FUN_00804b2c(&local_8,*(char **)(param_2 + 8));
    (**(code **)(param_1 + 0x138))
              (*(undefined4 *)(param_1 + 0x13c),param_1,*(undefined4 *)(param_2 + 4),param_2 + 0xc,
               local_8);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_008588ac;
  puStack_18 = (undefined1 *)0x8588a4;
  FUN_00804934(&local_8);
  return;
}

