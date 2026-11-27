// 008806b4 FUN_008806b4 size=314

undefined4 FUN_008806b4(int param_1,float *param_2,float *param_3,float *param_4,float *param_5)

{
  undefined4 uVar1;
  float local_34 [4];
  float local_24 [4];
  float local_14 [4];
  
  if (*(int *)(param_1 + 0x90) == 0) {
    uVar1 = 0;
  }
  else {
    FUN_0087d3f0(param_1,param_2,local_34);
    FUN_0085f9e4(local_14,local_34);
    FUN_0087d410(*(int *)(param_1 + 0x90),local_14,local_34);
    FUN_0085f9e4(local_14,local_34);
    FUN_0087d3f0(param_1,param_3,local_34);
    FUN_0085f9e4(local_24,local_34);
    FUN_0087d410(*(int *)(param_1 + 0x90),local_24,local_34);
    FUN_0085f9e4(local_24,local_34);
    FUN_008603ac(local_24);
    uVar1 = (**(code **)(**(int **)(param_1 + 0x90) + 0x54))
                      (*(int **)(param_1 + 0x90),local_14,local_24,param_4,param_5);
    if ((char)uVar1 != '\0') {
      if (param_5 != (float *)0x0) {
        FUN_0087d3f0(*(int *)(param_1 + 0x90),param_5,local_34);
        FUN_0085f9e4(param_5,local_34);
        FUN_0087d410(param_1,param_5,local_34);
        FUN_0085f9e4(param_5,local_34);
      }
      if (param_4 != (float *)0x0) {
        FUN_0087d3f0(*(int *)(param_1 + 0x90),param_4,local_34);
        FUN_0085f9e4(param_4,local_34);
        FUN_0087d410(param_1,param_4,local_34);
        FUN_0085f9e4(param_4,local_34);
      }
    }
  }
  return uVar1;
}

