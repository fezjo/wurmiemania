// 0087f2f8 FUN_0087f2f8 size=73

void FUN_0087f2f8(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_0087a7b8);
  if ((char)uVar1 != '\0') {
    (**(code **)(*(int *)param_1[0x24] + 8))((int *)param_1[0x24],param_2[0x24]);
    FUN_00804988(param_1 + 0x25,(undefined4 *)param_2[0x25]);
  }
  FUN_0087d92c(param_1,param_2);
  return;
}

