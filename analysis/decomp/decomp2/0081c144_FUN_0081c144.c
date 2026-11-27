// 0081c144 FUN_0081c144 size=55

void FUN_0081c144(int *param_1,int *param_2,undefined4 param_3)

{
  int iVar1;
  
  FUN_0081b86c(param_2,param_2,param_3,0,0);
  iVar1 = (**(code **)*param_2)();
  (**(code **)(*param_1 + 4))(param_1,iVar1);
  if (iVar1 != 0) {
    FUN_0081ba78(param_2,param_1[1],iVar1);
  }
  return;
}

