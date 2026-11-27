// 0083b0c0 FUN_0083b0c0 size=48

undefined4 FUN_0083b0c0(int *param_1,int *param_2,int *param_3)

{
  undefined4 uVar1;
  
  uVar1 = (**(code **)(*param_1 + 0x30))(param_1,param_2,param_3);
  if ((char)uVar1 != '\0') {
    FUN_0083b180(param_1,param_2,param_3);
  }
  return uVar1;
}

