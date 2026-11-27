// 00801a7c FUN_00801a7c size=182

void FUN_00801a7c(void)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  if (DAT_008c5049 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  }
  FUN_00801440(0x8c55e8);
  FUN_00801440(0x8c55f8);
  FUN_00801440(0x8c5624);
  DAT_008c5620 = LocalAlloc(0,0xff8);
  if (DAT_008c5620 != (HLOCAL)0x0) {
    iVar1 = 3;
    do {
      *(undefined4 *)((int)DAT_008c5620 + iVar1 * 4 + -0xc) = 0;
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0x401);
    DAT_008c560c = &DAT_008c5608;
    DAT_008c5608 = &DAT_008c5608;
    DAT_008c5614 = &DAT_008c5608;
    DAT_008c55c0 = 1;
  }
  *in_FS_OFFSET = uStack_10;
  if (DAT_008c5049 != '\0') {
    uStack_10 = 0x801b31;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  }
  return;
}

