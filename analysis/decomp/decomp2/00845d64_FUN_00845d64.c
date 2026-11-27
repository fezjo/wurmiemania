// 00845d64 FUN_00845d64 size=49

void FUN_00845d64(int *param_1,int *param_2,uint param_3)

{
  int *piVar1;
  undefined4 uVar2;
  
  FUN_00821eec(param_1,param_2,param_3);
  piVar1 = (int *)param_2[0xb];
  uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_00845924);
  if ((char)uVar2 != '\0') {
    FUN_00845e0c((int)param_1,(int)piVar1);
  }
  return;
}

