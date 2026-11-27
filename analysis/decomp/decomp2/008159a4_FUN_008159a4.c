// 008159a4 FUN_008159a4 size=72

void FUN_008159a4(int *param_1,undefined4 *param_2,int *param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (LPCWSTR)0x0;
  puStack_1c = &LAB_008159ec;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_00815ac0(param_1,param_2,(BSTR *)&local_8);
  FUN_00804bbc(param_3,local_8);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_008159f3;
  puStack_1c = (undefined1 *)0x8159eb;
  FUN_00805040(&local_8);
  return;
}

