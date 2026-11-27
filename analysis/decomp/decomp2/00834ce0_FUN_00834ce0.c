// 00834ce0 FUN_00834ce0 size=92

undefined4 FUN_00834ce0(int param_1)

{
  byte bVar1;
  DWORD dwThreadId;
  undefined4 uVar2;
  undefined4 uVar3;
  code *lpfn;
  undefined1 *lParam;
  undefined1 auStack_18 [4];
  HWND local_14;
  char local_c;
  
  uVar3 = 0;
  FUN_00834c1c((int)auStack_18);
  lParam = auStack_18;
  if (local_c != '\0') {
    lpfn = FUN_00834bc4;
    dwThreadId = GetWindowThreadProcessId(local_14,(LPDWORD)0x0);
    EnumThreadWindows(dwThreadId,lpfn,(LPARAM)lParam);
  }
  uVar2 = FUN_00834cc0();
  if ((char)uVar2 == '\0') {
    bVar1 = FUN_00834cc4(param_1,(int)auStack_18);
    if (bVar1 != 0) {
      FUN_00834d3c(param_1);
    }
    uVar3 = 1;
  }
  return uVar3;
}

