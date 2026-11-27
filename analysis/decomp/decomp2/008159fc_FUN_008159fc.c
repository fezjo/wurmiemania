// 008159fc FUN_008159fc size=72

void FUN_008159fc(int *param_1,undefined4 *param_2,LPCSTR param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (LPCWSTR)0x0;
  puStack_1c = &LAB_00815a44;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0080518c((BSTR)&local_8,param_3);
  FUN_00815ba8(param_1,param_2,local_8);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00815a4b;
  puStack_1c = (undefined1 *)0x815a43;
  FUN_00805040(&local_8);
  return;
}

