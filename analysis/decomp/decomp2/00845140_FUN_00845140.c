// 00845140 FUN_00845140 size=362

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00845140(void)

{
  UINT uMode;
  HMODULE hModule;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  
  if (PTR_DAT_008c4104[0xc] == '\0') {
    return;
  }
  uMode = SetErrorMode(0x8000);
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (DAT_008c5b90 == (FARPROC)0x0) {
    hModule = GetModuleHandleA("USER32");
    DAT_008c5b90 = GetProcAddress(hModule,"WINNLSEnableIME");
  }
  if (DAT_008c2c38 == (HMODULE)0x0) {
    DAT_008c2c38 = LoadLibraryA("imm32.dll");
    if (DAT_008c2c38 != (HMODULE)0x0) {
      DAT_008c5b94 = GetProcAddress(DAT_008c2c38,"ImmGetContext");
      DAT_008c5b98 = GetProcAddress(DAT_008c2c38,"ImmReleaseContext");
      DAT_008c5b9c = GetProcAddress(DAT_008c2c38,"ImmGetConversionStatus");
      DAT_008c5ba0 = GetProcAddress(DAT_008c2c38,"ImmSetConversionStatus");
      DAT_008c5ba4 = GetProcAddress(DAT_008c2c38,"ImmSetOpenStatus");
      _DAT_008c5ba8 = GetProcAddress(DAT_008c2c38,"ImmSetCompositionWindow");
      _DAT_008c5bac = GetProcAddress(DAT_008c2c38,"ImmSetCompositionFontA");
      _DAT_008c5bb0 = GetProcAddress(DAT_008c2c38,"ImmGetCompositionStringA");
      DAT_008c5bb4 = GetProcAddress(DAT_008c2c38,"ImmIsIME");
      _DAT_008c5bb8 = GetProcAddress(DAT_008c2c38,"ImmNotifyIME");
    }
  }
  *in_FS_OFFSET = uStack_18;
  uStack_18 = 0x8452a5;
  SetErrorMode(uMode);
  return;
}

