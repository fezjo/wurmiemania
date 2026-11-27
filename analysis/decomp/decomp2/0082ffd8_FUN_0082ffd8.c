// 0082ffd8 FUN_0082ffd8 size=97

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0082ffd8(void)

{
  byte *lpString;
  undefined4 uVar1;
  byte local_30 [32];
  undefined4 local_10;
  undefined1 local_c;
  DWORD local_8;
  undefined1 local_4;
  
  DAT_008c5a6c = RegisterWindowMessageA("commdlg_help");
  _DAT_008c5a70 = RegisterWindowMessageA("commdlg_FindReplace");
  uVar1 = 1;
  local_10 = DAT_008c5664;
  local_c = 0;
  local_8 = GetCurrentThreadId();
  local_4 = 0;
  lpString = FUN_00809960(local_30,(byte *)"WndProcPtr%.8X%.8X",&local_10,uVar1);
  DAT_008c2804 = GlobalAddAtomA((LPCSTR)lpString);
  return;
}

