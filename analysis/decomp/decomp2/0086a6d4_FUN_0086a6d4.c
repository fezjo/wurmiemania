// 0086a6d4 FUN_0086a6d4 size=116

void FUN_0086a6d4(int *param_1,int *param_2,int *param_3,float param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = FUN_00803d10(param_2,(int)PTR_PTR_00869830);
  if ((char)uVar2 != '\0') {
    uVar2 = FUN_00803d10(param_3,(int)PTR_PTR_00869830);
    if ((char)uVar2 != '\0') {
      if (param_3[2] != param_2[2]) {
        FUN_00804914("Assertion failure");
      }
      (**(code **)(*param_1 + 0x1c))(param_1,param_2[2]);
      iVar1 = param_2[2];
      param_1[2] = iVar1;
      FUN_0086013c(param_2[9],param_3[9],iVar1,param_1[9],param_4);
    }
  }
  return;
}

