// 0080c2c0 FUN_0080c2c0 size=185

void FUN_0080c2c0(int *param_1,LPCVOID param_2)

{
  DWORD DVar1;
  HANDLE pvVar2;
  HINSTANCE hInstance;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  byte *lpBuffer;
  undefined *lpBuffer_00;
  UINT uID;
  DWORD *pDVar3;
  CHAR *lpBuffer_01;
  LPOVERLAPPED p_Var4;
  int cchBufferMax;
  DWORD local_444;
  CHAR local_440 [64];
  byte local_400 [1024];
  
  FUN_0080c138(param_1,param_2,local_400,(byte *)0x400);
  if (*PTR_DAT_008c3f4c == '\0') {
    cchBufferMax = 0x40;
    lpBuffer_01 = local_440;
    uID = *(UINT *)(PTR_PTR_008c3c34 + 4);
    hInstance = (HINSTANCE)FUN_00805d04(DAT_008c5664);
    LoadStringA(hInstance,uID,lpBuffer_01,cchBufferMax);
    MessageBoxA((HWND)0x0,(LPCSTR)local_400,local_440,0x2010);
  }
  else {
    FUN_00802f0c(PTR_DAT_008c3c8c,extraout_EDX,extraout_ECX);
    FUN_008028a4();
    CharToOemA((LPCSTR)local_400,(LPSTR)local_400);
    pDVar3 = &local_444;
    p_Var4 = (LPOVERLAPPED)0x0;
    DVar1 = FUN_008092e8((char *)local_400);
    lpBuffer = local_400;
    pvVar2 = GetStdHandle(0xfffffff4);
    WriteFile(pvVar2,lpBuffer,DVar1,pDVar3,p_Var4);
    pDVar3 = &local_444;
    p_Var4 = (LPOVERLAPPED)0x0;
    DVar1 = 2;
    lpBuffer_00 = &DAT_0080c384;
    pvVar2 = GetStdHandle(0xfffffff4);
    WriteFile(pvVar2,lpBuffer_00,DVar1,pDVar3,p_Var4);
  }
  return;
}

