// 0084553c FUN_0084553c size=376

void FUN_0084553c(void)

{
  LPCSTR pCVar1;
  int *piVar2;
  HMODULE hModule;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 **ppuVar3;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_24;
  undefined1 local_20;
  DWORD local_1c;
  undefined1 local_18;
  undefined4 *local_14;
  DWORD local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = (undefined4 *)0x0;
  local_8 = (undefined4 *)0x0;
  puStack_30 = &LAB_008456b4;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  piVar2 = &local_8;
  local_10 = GetCurrentProcessId();
  local_c = 0;
  FUN_008099e0((byte *)"Delphi%.8X",&local_10,0,piVar2);
  FUN_00804988((int *)&DAT_008c5b4c,local_8);
  pCVar1 = FUN_00804df4(DAT_008c5b4c);
  DAT_008c5b48 = GlobalAddAtomA(pCVar1);
  ppuVar3 = &local_14;
  local_24 = DAT_008c5664;
  local_20 = 0;
  local_1c = GetCurrentThreadId();
  local_18 = 0;
  FUN_008099e0((byte *)"ControlOfs%.8X%.8X",&local_24,1,(int *)ppuVar3);
  FUN_00804988((int *)&DAT_008c5b50,local_14);
  pCVar1 = FUN_00804df4(DAT_008c5b50);
  DAT_008c5b4a = GlobalAddAtomA(pCVar1);
  pCVar1 = FUN_00804df4(DAT_008c5b50);
  DAT_008c5b54 = RegisterWindowMessageA(pCVar1);
  DAT_008c5b8c = FUN_008195cc((int *)PTR_DAT_00816a58,'\x01',extraout_ECX);
  FUN_00845140();
  DAT_008c5b3c = FUN_00844f68((int *)PTR_LAB_00836e48,'\x01',extraout_ECX_00);
  piVar2 = FUN_00856fd0((int *)PTR_PTR_00850380,'\x01',(int *)0x0);
  *(int **)PTR_DAT_008c40cc = piVar2;
  piVar2 = FUN_008580b4((int *)PTR_PTR_00850458,'\x01',(int *)0x0);
  *(int **)PTR_DAT_008c3eb8 = piVar2;
  FUN_00859d44(*(int *)PTR_DAT_008c3eb8,'\x01');
  FUN_00818aa4((int)PTR_DAT_00834f2c,0x8371cc,0x8371bc);
  hModule = GetModuleHandleA("USER32");
  if (hModule != (HMODULE)0x0) {
    DAT_008c2b08 = GetProcAddress(hModule,"AnimateWindow");
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_008456bb;
  puStack_30 = (undefined1 *)0x8456ab;
  FUN_00804934((int *)&local_14);
  puStack_30 = (undefined1 *)0x8456b3;
  FUN_00804934(&local_8);
  return;
}

