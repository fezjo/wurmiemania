// 00890a98 FUN_00890a98 size=22

void FUN_00890a98(int *param_1)

{
  LPCSTR pszSound;
  HMODULE hmod;
  DWORD fdwSound;
  
  fdwSound = 5;
  hmod = (HMODULE)0x0;
  pszSound = (LPCSTR)(**(code **)(*param_1 + 0x14))();
  PlaySoundA(pszSound,hmod,fdwSound);
  return;
}

