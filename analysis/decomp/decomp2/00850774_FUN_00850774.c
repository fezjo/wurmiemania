// 00850774 FUN_00850774 size=58

int FUN_00850774(undefined4 param_1)

{
  DWORD dwThreadId;
  code *lpfn;
  LPARAM lParam;
  
  DAT_008c2d64 = 0;
  DAT_008c2d68 = 0;
  lParam = 0;
  lpfn = FUN_00850710;
  DAT_008c2d60 = param_1;
  dwThreadId = GetCurrentThreadId();
  EnumThreadWindows(dwThreadId,lpfn,lParam);
  if (DAT_008c2d64 == 0) {
    return DAT_008c2d68;
  }
  return DAT_008c2d64;
}

