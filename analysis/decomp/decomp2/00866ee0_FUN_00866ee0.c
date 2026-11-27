// 00866ee0 FUN_00866ee0 size=55

void FUN_00866ee0(void)

{
  if (DAT_008c8544 != (HMODULE)0x0) {
    FreeLibrary(DAT_008c8544);
    DAT_008c8544 = (HMODULE)0x0;
  }
  if (DAT_008c8548 != (HMODULE)0x0) {
    FreeLibrary(DAT_008c8548);
    DAT_008c8548 = (HMODULE)0x0;
  }
  return;
}

