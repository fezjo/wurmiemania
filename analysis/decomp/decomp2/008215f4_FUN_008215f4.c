// 008215f4 FUN_008215f4 size=70

void FUN_008215f4(int param_1,undefined4 *param_2)

{
  uint extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  puStack_18 = &LAB_0082163a;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00804c40(&local_8,*(undefined4 **)(param_1 + 0x2c),param_2);
  FUN_00821658(param_1,local_8,extraout_ECX);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00821641;
  puStack_18 = (undefined1 *)0x821639;
  FUN_00804934(&local_8);
  return;
}

