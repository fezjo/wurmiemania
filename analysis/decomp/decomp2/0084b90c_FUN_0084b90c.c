// 0084b90c FUN_0084b90c size=40

void FUN_0084b90c(int *param_1,uint *param_2)

{
  undefined1 in_ZF;
  
  FUN_00804d40((uint *)param_1[0xc],param_2);
  if (!(bool)in_ZF) {
    FUN_00804988(param_1 + 0xc,param_2);
    (**(code **)(*param_1 + 0x3c))(param_1,1);
  }
  return;
}

