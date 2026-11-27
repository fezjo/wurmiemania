// 0085a1d0 FUN_0085a1d0 size=65

void FUN_0085a1d0(int param_1,UINT param_2,undefined1 param_3)

{
  UINT_PTR UVar1;
  
  FUN_0085a214(param_1);
  UVar1 = SetTimer((HWND)0x0,0,param_2,FUN_00857e58);
  *(short *)(param_1 + 0x8a) = (short)UVar1;
  *(undefined1 *)(param_1 + 0x89) = param_3;
  if (*(short *)(param_1 + 0x8a) == 0) {
    FUN_0085a3c8(param_1);
  }
  return;
}

