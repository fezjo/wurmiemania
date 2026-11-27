// 0085e8dc FUN_0085e8dc size=104

void FUN_0085e8dc(int *param_1)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)0x85e8f3;
  local_8 = param_1;
  FUN_00806348(param_1);
  piVar1 = local_8;
  puStack_2c = &LAB_0085e944;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0x18))();
  *in_FS_OFFSET = piVar1;
  FUN_008062d4(&local_8);
  return;
}

