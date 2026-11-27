// 00834650 FUN_00834650 size=248

void FUN_00834650(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined *dwData;
  LPCSTR lpszHelp;
  HWND hWndMain;
  undefined4 *in_FS_OFFSET;
  UINT uCommand;
  undefined4 uVar5;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int local_20;
  int local_1c;
  undefined1 local_18;
  int local_14;
  undefined1 local_10;
  undefined *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  local_8 = (char *)0x0;
  local_c = (undefined *)0x0;
  puStack_30 = &LAB_00834748;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 == 0) {
    piVar3 = FUN_0080c468((int *)PTR_DAT_0082cf28,'\x01',(undefined4 *)&LAB_008341f0);
    FUN_00804350((int)piVar3);
    puVar1 = puStack_2c;
  }
  puStack_2c = puVar1;
  piVar3 = &local_8;
  local_18 = 0xb;
  local_1c = param_2;
  FUN_0083439c(param_1,0,&local_20);
  local_14 = local_20;
  local_10 = 0xb;
  FUN_008099e0((byte *)"IE(AL(\"%s\",4),\"AL(\\\"%0:s\\\",3)\",\"JK(\\\"%1:s\\\",\\\"%0:s\\\")\")",
               &local_1c,1,piVar3);
  uVar5 = 0x8346c9;
  uVar4 = FUN_00834ce0(param_1);
  if ((char)uVar4 != '\0') {
    FUN_0083439c(param_1,0,(int *)&local_c);
    uVar5 = 0;
    cVar2 = FUN_00834c38(param_1,'\x01',local_8,0);
    if ((cVar2 != '\0') && (local_c != (undefined *)0x0)) {
      *(undefined1 *)(param_1 + 0x10) = 1;
      FUN_00804988((int *)(param_1 + 0x14),(undefined4 *)local_8);
      dwData = FUN_00804df4(local_8);
      uCommand = 0x102;
      lpszHelp = FUN_00804df4(local_c);
      hWndMain = (HWND)(**(code **)(**(int **)(param_1 + 0x1c) + 0xc))();
      WinHelpA(hWndMain,lpszHelp,uCommand,(ULONG_PTR)dwData);
    }
  }
  *in_FS_OFFSET = uVar5;
  puStack_30 = &LAB_0083474f;
  uStack_34 = 0x83473a;
  FUN_00804934(&local_20);
  uStack_34 = 0x834747;
  FUN_00804958((int *)&local_c,2);
  return;
}

