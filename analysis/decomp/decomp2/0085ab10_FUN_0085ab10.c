// 0085ab10 FUN_0085ab10 size=35

void FUN_0085ab10(void)

{
  HMODULE hModule;
  
  hModule = GetModuleHandleA("User32.dll");
  if (hModule != (HMODULE)0x0) {
    DAT_008c2d54 = GetProcAddress(hModule,"SetLayeredWindowAttributes");
  }
  return;
}

