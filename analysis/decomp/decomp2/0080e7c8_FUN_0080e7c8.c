// 0080e7c8 FUN_0080e7c8 size=96

void FUN_0080e7c8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4,
                 undefined4 param_5,int param_6,undefined4 param_7,BSTR param_8)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (LPCSTR)0x0;
  if (param_8 != (BSTR)0x0) {
    param_2 = 0;
    param_8[0] = L'\0';
    param_8[1] = L'\0';
  }
  puStack_14 = &LAB_0080e828;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (param_6 == 0x400) {
    FUN_0080a13c(&local_8,param_2,param_3,param_4);
    FUN_0080518c(param_8,local_8);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0080e82f;
  puStack_14 = (undefined1 *)0x80e827;
  FUN_00804934(&local_8);
  return;
}

