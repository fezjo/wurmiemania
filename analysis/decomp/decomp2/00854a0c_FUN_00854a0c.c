// 00854a0c FUN_00854a0c size=77

void FUN_00854a0c(int *param_1)

{
  HWND pHVar1;
  HWND pHVar2;
  
  if (((int *)param_1[0x88] != (int *)0x0) && (param_1[0x94] == 0)) {
    param_1 = (int *)param_1[0x88];
  }
  pHVar1 = (HWND)FUN_00840888(param_1);
  SetFocus(pHVar1);
  pHVar1 = (HWND)FUN_00840888(param_1);
  pHVar2 = GetFocus();
  if (pHVar1 == pHVar2) {
    FUN_0083b254((int)param_1,0xb029,0,0);
  }
  return;
}

