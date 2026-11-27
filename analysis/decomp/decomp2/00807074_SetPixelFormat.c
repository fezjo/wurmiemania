// 00807074 SetPixelFormat size=6

BOOL __stdcall SetPixelFormat(HDC hdc,int format,PIXELFORMATDESCRIPTOR *ppfd)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00807074. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = SetPixelFormat(hdc,format,ppfd);
  return BVar1;
}

