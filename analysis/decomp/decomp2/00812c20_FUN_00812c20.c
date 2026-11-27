// 00812c20 FUN_00812c20 size=182

void FUN_00812c20(undefined4 param_1,BSTR param_2)

{
  DWORD DVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  byte *local_14;
  LPCSTR local_10;
  byte *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (LPCSTR)0x0;
  local_c = (byte *)0x0;
  local_10 = (LPCSTR)0x0;
  local_14 = (byte *)0x0;
  puStack_24 = &LAB_00812cd6;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  FUN_00805040((undefined4 *)param_2);
  DVar1 = (**(code **)PTR_DAT_008c3f6c)();
  FUN_0080f7dc(DVar1,CONCAT22(extraout_var_00,0xb),CONCAT22(extraout_var,8));
  if (DAT_008c235c != '\0') {
    if (DAT_008c235c == '\x01') {
      FUN_00804bbc((int *)&local_c,*(LPCWSTR *)param_2);
      FUN_008088f4(local_c,&local_8);
      FUN_0080518c(param_2,local_8);
    }
    else if (DAT_008c235c == '\x02') {
      FUN_00804bbc((int *)&local_14,*(LPCWSTR *)param_2);
      FUN_008088b8(local_14,(int *)&local_10);
      FUN_0080518c(param_2,local_10);
    }
    else {
      FUN_0080f3e4();
    }
  }
  *in_FS_OFFSET = param_1;
  FUN_00804958((int *)&local_14,4);
  return;
}

