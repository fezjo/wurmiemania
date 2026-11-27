// 0082c60c FUN_0082c60c size=191

void FUN_0082c60c(byte param_1,undefined4 param_2,undefined *param_3)

{
  LPCSTR lpProcName;
  FARPROC pFVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x82c622;
  local_8 = param_3;
  FUN_00804de4((int)param_3);
  puStack_1c = &LAB_0082c6cb;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((&DAT_008c5920)[param_1] == '\0') {
    if (DAT_008c591c == (HMODULE)0x0) {
      pFVar1 = (FARPROC)0x0;
    }
    else {
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      if (((param_1 == 0) &&
          (puStack_18 = (undefined1 *)((int)register0x00000010 + -4), DAT_008c5928 == '\0')) &&
         (puStack_18 = (undefined1 *)((int)register0x00000010 + -4),
         DAT_008c5908 = FUN_0082c60c(4,DAT_008c5908,"GetMonitorInfoA"), DAT_008c5928 == '\0')) {
        FUN_00804934(&local_8);
      }
      lpProcName = FUN_00804df4(local_8);
      pFVar1 = GetProcAddress(DAT_008c591c,lpProcName);
    }
    if ((pFVar1 != (FARPROC)0x0) && (param_1 != 0)) {
      DAT_008c5928 = '\x01';
    }
    (&DAT_008c5920)[param_1] = 1;
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0082c6d2;
  puStack_1c = (undefined1 *)0x82c6ca;
  FUN_00804934(&local_8);
  return;
}

