// 0087ce74 FUN_0087ce74 size=112

void FUN_0087ce74(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  FUN_00821e04(param_1,param_2);
  if ((*(int *)(param_1 + 0x80) == 0) || (*(int *)(*(int *)(param_1 + 0x80) + 0xc) < 1)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  (**(code **)(*param_2 + 8))
            (param_2,"BehavioursData",uVar1,&LAB_0087cf10,param_1,FUN_0087cf6c,param_1);
  if ((*(int *)(param_1 + 0x84) == 0) || (*(int *)(*(int *)(param_1 + 0x84) + 0xc) < 1)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  (**(code **)(*param_2 + 8))(param_2,"EffectsData",uVar1,FUN_0087cfc8,param_1,FUN_0087d024,param_1)
  ;
  return;
}

