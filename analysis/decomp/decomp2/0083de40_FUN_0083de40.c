// 0083de40 FUN_0083de40 size=61

void FUN_0083de40(int *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  
  cVar1 = FUN_00803d80(param_1,param_2,param_3);
  FUN_0083dde0(param_1);
  FUN_0083df7c(param_1);
  if ((cVar1 != '\0') && (param_1[0x60] != 0)) {
    SetFocus((HWND)param_1[0x60]);
  }
  return;
}

