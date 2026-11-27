// 0082de9c FUN_0082de9c size=353

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0082de9c(void)

{
  HMODULE hModule;
  
  hModule = GetModuleHandleA("comctl32.dll");
  if (hModule != (HMODULE)0x0) {
    DAT_008c596c = GetProcAddress(hModule,"InitializeFlatSB");
    _DAT_008c5970 = GetProcAddress(hModule,"UninitializeFlatSB");
    _DAT_008c5964 = GetProcAddress(hModule,"FlatSB_GetScrollProp");
    DAT_008c5968 = GetProcAddress(hModule,"FlatSB_SetScrollProp");
    _DAT_008c5940 = GetProcAddress(hModule,"FlatSB_EnableScrollBar");
    if (_DAT_008c5940 == (FARPROC)0x0) {
      _DAT_008c5940 = (FARPROC)&DAT_008071d4;
    }
    _DAT_008c5944 = GetProcAddress(hModule,"FlatSB_ShowScrollBar");
    if (_DAT_008c5944 == (FARPROC)0x0) {
      _DAT_008c5944 = (FARPROC)&DAT_0080759c;
    }
    _DAT_008c5948 = GetProcAddress(hModule,"FlatSB_GetScrollRange");
    if (_DAT_008c5948 == (FARPROC)0x0) {
      _DAT_008c5948 = (FARPROC)&DAT_00807324;
    }
    DAT_008c594c = GetProcAddress(hModule,"FlatSB_GetScrollInfo");
    if (DAT_008c594c == (FARPROC)0x0) {
      DAT_008c594c = (FARPROC)&DAT_00807314;
    }
    DAT_008c5950 = GetProcAddress(hModule,"FlatSB_GetScrollPos");
    if (DAT_008c5950 == (FARPROC)0x0) {
      DAT_008c5950 = (FARPROC)&DAT_0080731c;
    }
    DAT_008c5954 = GetProcAddress(hModule,"FlatSB_SetScrollPos");
    if (DAT_008c5954 == (FARPROC)0x0) {
      DAT_008c5954 = (FARPROC)&DAT_0080754c;
    }
    DAT_008c5958 = GetProcAddress(hModule,"FlatSB_SetScrollInfo");
    if (DAT_008c5958 == (FARPROC)0x0) {
      DAT_008c5958 = (FARPROC)&DAT_00807544;
    }
    _DAT_008c595c = GetProcAddress(hModule,"FlatSB_SetScrollRange");
    if (_DAT_008c595c == (FARPROC)0x0) {
      _DAT_008c595c = (FARPROC)&DAT_00807554;
    }
  }
  return;
}

