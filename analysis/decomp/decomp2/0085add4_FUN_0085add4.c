// 0085add4 FUN_0085add4 size=211

void FUN_0085add4(void)

{
  LPCSTR lpString2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1b0;
  undefined1 *puStack_1ac;
  undefined1 *puStack_1a8;
  char *local_1a0;
  undefined *local_19c;
  CHAR local_198 [256];
  _OSVERSIONINFOA local_98;
  
  puStack_1a8 = (undefined1 *)(&local_98 + 1);
  local_1a0 = (char *)0x0;
  local_19c = (undefined *)0x0;
  puStack_1ac = &LAB_0085aea7;
  uStack_1b0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1b0;
  local_98.dwOSVersionInfoSize = 0x94;
  GetVersionExA(&local_98);
  local_198[0] = '\0';
  FUN_00802a70(0,(int *)&local_19c);
  lpString2 = FUN_00804df4(local_19c);
  lstrcatA(local_198,lpString2);
  CharUpperBuffA(local_198,0x100);
  if (local_98.dwPlatformId == 2) {
    FUN_00804ba4((int *)&local_1a0,local_198,0x100);
    FUN_00804f38("DELPHI32.EXE",local_1a0);
  }
  *in_FS_OFFSET = uStack_1b0;
  puStack_1a8 = &LAB_0085aeae;
  puStack_1ac = (undefined1 *)0x85aea6;
  FUN_00804958((int *)&local_1a0,2);
  return;
}

