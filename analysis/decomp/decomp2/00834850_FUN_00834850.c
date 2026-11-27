// 00834850 FUN_00834850 size=246

void FUN_00834850(int param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  LPCSTR lpszHelp;
  HWND hWndMain;
  int *in_FS_OFFSET;
  UINT uCommand;
  byte *dwData;
  int iVar3;
  int iStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  char *local_114;
  undefined4 local_110;
  undefined1 local_10c;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_120 = local_108 + 0x104;
  local_114 = (char *)0x0;
  local_8 = (undefined *)0x0;
  puStack_124 = &LAB_00834946;
  iStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_128;
  local_10c = 0xb;
  local_110 = param_2;
  FUN_008099a0(local_108,(byte *)0xff,(byte *)"JumpID(\"\",\"%s\")",0,&local_110);
  FUN_0083439c(param_1,0,&local_8);
  iVar3 = 0x8348b6;
  uVar2 = FUN_00834ce0(param_1);
  if ((char)uVar2 != '\0') {
    iVar3 = 0;
    FUN_00804ba4((int *)&local_114,(char *)local_108,0x100);
    cVar1 = FUN_00834c38(param_1,'\x01',local_114,iVar3);
    if ((cVar1 != '\0') && (local_8 != (undefined *)0x0)) {
      *(undefined1 *)(param_1 + 0x10) = 1;
      FUN_00804ba4((int *)(param_1 + 0x14),(char *)local_108,0x100);
      dwData = local_108;
      uCommand = 0x102;
      lpszHelp = FUN_00804df4(local_8);
      hWndMain = (HWND)(**(code **)(**(int **)(param_1 + 0x1c) + 0xc))();
      WinHelpA(hWndMain,lpszHelp,uCommand,(ULONG_PTR)dwData);
    }
  }
  *in_FS_OFFSET = iVar3;
  puStack_124 = &LAB_0083494d;
  iStack_128 = 0x83493d;
  FUN_00804934((int *)&local_114);
  iStack_128 = 0x834945;
  FUN_00804934(&local_8);
  return;
}

