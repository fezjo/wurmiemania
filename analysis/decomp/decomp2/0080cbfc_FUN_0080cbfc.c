// 0080cbfc FUN_0080cbfc size=207

void FUN_0080cbfc(int param_1)

{
  LPCSTR pCVar1;
  DWORD dwLen;
  LPVOID lpData;
  BOOL BVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  DWORD *lpdwHandle;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  uint local_1c;
  LPVOID local_18;
  LPVOID local_14;
  DWORD local_10;
  undefined *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined *)0x0;
  puStack_28 = &LAB_0080ccd2;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_8 = 0xffffffff;
  FUN_008049cc((int *)&local_c,param_1);
  thunk_FUN_00804e00((int *)&local_c);
  lpdwHandle = &local_10;
  pCVar1 = FUN_00804df4(local_c);
  uStack_38 = 0x80cc43;
  dwLen = GetFileVersionInfoSizeA(pCVar1,lpdwHandle);
  if (dwLen == 0) {
    *in_FS_OFFSET = uStack_2c;
    puStack_24 = &LAB_0080ccd9;
    puStack_28 = (undefined1 *)0x80ccd1;
    FUN_00804934((int *)&local_c);
    return;
  }
  lpData = (LPVOID)FUN_0080273c(dwLen);
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_14 = lpData;
  pCVar1 = FUN_00804df4(local_c);
  BVar2 = GetFileVersionInfoA(pCVar1,local_10,dwLen,lpData);
  if (BVar2 != 0) {
    BVar2 = VerQueryValueA(local_14,"\\",&local_18,&local_1c);
    if (BVar2 != 0) {
      local_8 = *(undefined4 *)((int)local_18 + 8);
    }
  }
  *in_FS_OFFSET = uStack_38;
  FUN_0080275c((int)local_14);
  return;
}

