// 0083fa88 FUN_0083fa88 size=50

void FUN_0083fa88(int *param_1,int *param_2,DWORD param_3)

{
  bool bVar1;
  
  if ((((short)param_2[1] == 1) || ((short)param_2[1] == 2)) &&
     (bVar1 = FUN_0083e508((HWND)param_2[2],param_2,param_3), bVar1)) {
    return;
  }
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  return;
}

