// 008050a0 FUN_008050a0 size=138

void FUN_008050a0(BSTR param_1,LPCSTR param_2,int param_3)

{
  UINT UVar1;
  UINT UVar2;
  BSTR local_1010 [1024];
  
  local_1010[0] = param_1;
  if (param_3 < 1) {
    FUN_00805040((undefined4 *)param_1);
  }
  else {
    UVar2 = param_3 + 1;
    if (((int)UVar2 < 0x7ff) &&
       (UVar1 = FUN_00804a74((LPWSTR)local_1010,0x7ff,param_2,param_3), 0 < (int)UVar1)) {
      FUN_0080512c(param_1,(OLECHAR *)local_1010,UVar1);
      return;
    }
    FUN_00805288((int *)param_1,UVar2);
    UVar2 = FUN_00804a74(*(LPWSTR *)param_1,UVar2,param_2,param_3);
    if ((int)UVar2 < 0) {
      UVar2 = 0;
    }
    FUN_00805288((int *)param_1,UVar2);
  }
  return;
}

