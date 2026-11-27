// 008349d8 FUN_008349d8 size=128

void FUN_008349d8(int param_1,ULONG_PTR param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  LPCSTR lpszHelp;
  HWND hWndMain;
  ULONG_PTR *in_FS_OFFSET;
  UINT uCommand;
  ULONG_PTR UVar3;
  ULONG_PTR UStack_20;
  undefined1 *puStack_1c;
  int iStack_18;
  undefined4 local_8;
  
  iStack_18 = (int)register0x00000010 + -4;
  local_8 = (undefined *)0x0;
  puStack_1c = &LAB_00834a58;
  UStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = (ULONG_PTR)&UStack_20;
  FUN_0083439c(param_1,param_3,&local_8);
  UVar3 = 0x834a07;
  uVar2 = FUN_00834ce0(param_1);
  if ((char)uVar2 != '\0') {
    UVar3 = param_2;
    cVar1 = FUN_00834c38(param_1,'\0',(char *)0x0,param_2);
    if ((cVar1 != '\0') && (local_8 != (undefined *)0x0)) {
      *(undefined1 *)(param_1 + 0x10) = 0;
      *(ULONG_PTR *)(param_1 + 0x18) = param_2;
      uCommand = 1;
      lpszHelp = FUN_00804df4(local_8);
      hWndMain = (HWND)(**(code **)(**(int **)(param_1 + 0x1c) + 0xc))();
      WinHelpA(hWndMain,lpszHelp,uCommand,param_2);
    }
  }
  *in_FS_OFFSET = UVar3;
  puStack_1c = &LAB_00834a5f;
  UStack_20 = 0x834a57;
  FUN_00804934(&local_8);
  return;
}

