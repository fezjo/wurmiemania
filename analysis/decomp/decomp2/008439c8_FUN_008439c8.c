// 008439c8 FUN_008439c8 size=218

void FUN_008439c8(int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  undefined1 local_c [8];
  
  if ((byte)(*(char *)(*(int *)(param_1 + 0x14) + 0x5b) - 1U) < 2) {
    FUN_008438e8(*param_4 + 1,param_4[1] + 1,param_3,(int)(local_c + 8));
    FUN_00843940(*param_4 + 3,param_4[1] + *(int *)(param_1 + 0x18) + 1,*param_4 + 5,param_4[3] + -2
                 ,(int)(local_c + 8));
    FUN_00843940(*param_4 + 6,param_4[1] + *(int *)(param_1 + 0x18) + 1,*param_4 + 8,param_4[3] + -2
                 ,(int)(local_c + 8));
  }
  else {
    FUN_008438e8((param_4[2] - *(int *)(param_1 + 0x18)) + 1,param_4[1] + 1,param_3,
                 (int)(local_c + 8));
    FUN_00843940(*param_4 + 2,param_4[1] + 3,(param_4[2] - *(int *)(param_1 + 0x18)) + -2,
                 param_4[1] + 5,(int)(local_c + 8));
    FUN_00843940(*param_4 + 2,param_4[1] + 6,(param_4[2] - *(int *)(param_1 + 0x18)) + -2,
                 param_4[1] + 8,(int)(local_c + 8));
  }
  return;
}

