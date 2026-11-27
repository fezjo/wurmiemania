// 008345c8 FUN_008345c8 size=123

void FUN_008345c8(int param_1)

{
  undefined4 uVar1;
  LPCSTR lpszHelp;
  HWND hWndMain;
  undefined4 *in_FS_OFFSET;
  UINT uCommand;
  ULONG_PTR dwData;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  local_c = 0;
  puStack_18 = &LAB_00834643;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar1 = FUN_00834ce0(param_1);
  if ((char)uVar1 != '\0') {
    *(undefined1 *)(param_1 + 0x10) = 2;
    (**(code **)(**(int **)(param_1 + 0x1c) + 0x10))(*(int **)(param_1 + 0x1c),&local_c);
    FUN_0083439c(param_1,local_c,&local_8);
    if (local_8 != (undefined *)0x0) {
      dwData = 0;
      uCommand = 3;
      lpszHelp = FUN_00804df4(local_8);
      hWndMain = (HWND)(**(code **)(**(int **)(param_1 + 0x1c) + 0xc))();
      WinHelpA(hWndMain,lpszHelp,uCommand,dwData);
    }
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0083464a;
  puStack_18 = (undefined1 *)0x834642;
  FUN_00804958(&local_c,2);
  return;
}

