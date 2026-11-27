// 00819f30 FUN_00819f30 size=32

undefined4 FUN_00819f30(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uStack_8;
  
  uStack_8 = param_3;
  uStack_8 = (**(code **)(param_1[1] + 0x1c))(param_1[1],1,param_1);
  (**(code **)(*param_1 + 0xc))(param_1,&uStack_8);
  return uStack_8;
}

