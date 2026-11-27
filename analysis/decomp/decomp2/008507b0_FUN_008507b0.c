// 008507b0 FUN_008507b0 size=32

bool FUN_008507b0(HWND param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = DAT_008c2d5c;
  SendMessageA(param_1,param_2 & 0xffff,0,0);
  return iVar1 == DAT_008c2d5c;
}

