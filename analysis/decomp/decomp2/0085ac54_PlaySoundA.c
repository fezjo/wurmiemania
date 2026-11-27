// 0085ac54 PlaySoundA size=6

BOOL __stdcall PlaySoundA(LPCSTR pszSound,HMODULE hmod,DWORD fdwSound)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x0085ac54. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = PlaySoundA(pszSound,hmod,fdwSound);
  return BVar1;
}

