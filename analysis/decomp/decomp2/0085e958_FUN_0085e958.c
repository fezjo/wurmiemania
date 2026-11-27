// 0085e958 FUN_0085e958 size=112

void FUN_0085e958(int *param_1)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)0x85e973;
  local_8 = param_1;
  FUN_00806348(param_1);
  piVar1 = local_8;
  puStack_34 = &LAB_0085e9c8;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0x18))();
  *in_FS_OFFSET = piVar1;
  FUN_008062d4(&local_8);
  return;
}

