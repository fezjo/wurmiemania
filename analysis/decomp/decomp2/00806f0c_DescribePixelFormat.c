// 00806f0c DescribePixelFormat size=6

int __stdcall DescribePixelFormat(HDC hdc,int iPixelFormat,UINT nBytes,LPPIXELFORMATDESCRIPTOR ppfd)

{
  int iVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00806f0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar1 = DescribePixelFormat(hdc,iPixelFormat,nBytes,ppfd);
  return iVar1;
}

