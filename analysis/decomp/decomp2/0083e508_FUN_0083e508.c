// 0083e508 FUN_0083e508 size=51

bool FUN_0083e508(HWND param_1,int *param_2,DWORD param_3)

{
  HANDLE pvVar1;
  int iVar2;
  
  pvVar1 = FUN_00836f9c(param_1,param_2,param_3);
  if (pvVar1 != (HANDLE)0x0) {
    iVar2 = FUN_0083b254((int)pvVar1,*param_2 + 0xbc00,param_2[1],param_2[2]);
    param_2[3] = iVar2;
  }
  return pvVar1 != (HANDLE)0x0;
}

