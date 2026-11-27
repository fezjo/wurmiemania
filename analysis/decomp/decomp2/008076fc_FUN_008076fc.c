// 008076fc FUN_008076fc size=85

HWND FUN_008076fc(LPCSTR param_1,LPCSTR param_2,DWORD param_3,LPVOID param_4,HINSTANCE param_5,
                 HMENU param_6,HWND param_7,int param_8,int param_9,int param_10,int param_11)

{
  undefined2 uVar1;
  HWND pHVar2;
  
  uVar1 = FUN_00802b14();
  pHVar2 = CreateWindowExA(0,param_1,param_2,param_3,param_11,param_10,param_9,param_8,param_7,
                           param_6,param_5,param_4);
  FUN_00802b04(uVar1);
  return pHVar2;
}

