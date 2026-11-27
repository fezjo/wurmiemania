// 0086f380 FUN_0086f380 size=49

void FUN_0086f380(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_0086eed4);
  if ((char)uVar1 == '\0') {
    FUN_0081995c(param_1,param_2);
    return;
  }
  FUN_00804988(param_1 + 2,(undefined4 *)param_2[2]);
  return;
}

