// 00804a90 FUN_00804a90 size=140

void FUN_00804a90(int *param_1,LPCWSTR param_2,int param_3)

{
  uint uVar1;
  int *local_1010 [1024];
  
  local_1010[0] = param_1;
  if (param_3 < 1) {
    FUN_00804934(param_1);
  }
  else {
    if ((param_3 + 1 < 0x7ff) &&
       (uVar1 = FUN_00804a54((LPSTR)local_1010,0xfff,param_2,param_3), -1 < (int)uVar1)) {
      FUN_00804a24(param_1,local_1010,uVar1);
      return;
    }
    uVar1 = (param_3 + 1) * 2;
    FUN_00804f80(param_1,uVar1);
    uVar1 = FUN_00804a54((LPSTR)*param_1,uVar1,param_2,param_3);
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    FUN_00804f80(param_1,uVar1);
  }
  return;
}

