// 00804824 FUN_00804824 size=211

void FUN_00804824(void)

{
  HMODULE hLibModule;
  code *pcVar1;
  undefined4 uVar2;
  DWORD extraout_ECX;
  undefined1 *extraout_ECX_00;
  int iVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  
  bVar6 = 0;
  pcVar1 = DAT_008c5044;
  if (DAT_008c565c == 0) {
    while (DAT_008c5044 = pcVar1, pcVar1 != (code *)0x0) {
      DAT_008c5044 = (code *)0x0;
      (*pcVar1)();
      pcVar1 = DAT_008c5044;
    }
  }
  if (DAT_008c2004 != 0) {
    uVar2 = FUN_0080470c();
    FUN_00804798(uVar2,extraout_EDX,extraout_ECX);
    DAT_008c2004 = 0;
  }
  while( true ) {
    if ((DAT_008c565c == 2) && (DAT_008c2000 == 0)) {
      DAT_008c5640 = 0;
    }
    FUN_0080459c();
    if (((DAT_008c565c < 2) || (DAT_008c2000 != 0)) && (DAT_008c5644 != (undefined4 *)0x0)) {
      FUN_00806264(DAT_008c5644,extraout_EDX_00,extraout_ECX_00);
      hLibModule = (HMODULE)DAT_008c5644[4];
      if ((hLibModule != (HMODULE)DAT_008c5644[1]) && (hLibModule != (HMODULE)0x0)) {
        FreeLibrary(hLibModule);
      }
    }
    FUN_00804574();
    if (DAT_008c565c == 1) {
      (*DAT_008c5658)();
    }
    if (DAT_008c565c != 0) {
      FUN_00804768();
    }
    if (DAT_008c5634 == (undefined4 *)0x0) break;
    puVar4 = DAT_008c5634;
    puVar5 = &DAT_008c5634;
    for (iVar3 = 0xb; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + (uint)bVar6 * -2 + 1;
      puVar5 = puVar5 + (uint)bVar6 * -2 + 1;
    }
  }
  if (DAT_008c5024 != (code *)0x0) {
    (*DAT_008c5024)();
  }
                    /* WARNING: Subroutine does not return */
  ExitProcess(DAT_008c2000);
}

