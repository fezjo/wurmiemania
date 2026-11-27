// 00866f98 FUN_00866f98 size=118

undefined4 FUN_00866f98(undefined *param_1,undefined *param_2)

{
  LPCSTR pCVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  FUN_00866ee0();
  pCVar1 = FUN_00804df4(param_1);
  DAT_008c8544 = LoadLibraryA(pCVar1);
  pCVar1 = FUN_00804df4(param_2);
  DAT_008c8548 = LoadLibraryA(pCVar1);
  if ((DAT_008c8544 == (HMODULE)0x0) || (DAT_008c8548 == (HMODULE)0x0)) {
    if (DAT_008c8544 != (HMODULE)0x0) {
      FreeLibrary(DAT_008c8544);
    }
    if (DAT_008c8548 != (HMODULE)0x0) {
      FreeLibrary(DAT_008c8548);
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

