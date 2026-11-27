// 00834d3c FUN_00834d3c size=125

void FUN_00834d3c(int param_1)

{
  DWORD DVar1;
  DWORD DVar2;
  LPCSTR lpszHelp;
  HWND hWndMain;
  undefined4 *in_FS_OFFSET;
  UINT uCommand;
  ULONG_PTR dwData;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  puStack_18 = &LAB_00834db9;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0083479c(param_1);
  DVar1 = GetTickCount();
  do {
    Sleep(0);
    DVar2 = GetTickCount();
  } while (DVar2 - DVar1 < 0x3e9);
  FUN_0083439c(param_1,0,&local_8);
  if (local_8 != (undefined *)0x0) {
    dwData = 0;
    uCommand = 9;
    lpszHelp = FUN_00804df4(local_8);
    hWndMain = (HWND)(**(code **)(**(int **)(param_1 + 0x1c) + 0xc))();
    WinHelpA(hWndMain,lpszHelp,uCommand,dwData);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00834dc0;
  puStack_18 = (undefined1 *)0x834db8;
  FUN_00804934(&local_8);
  return;
}

