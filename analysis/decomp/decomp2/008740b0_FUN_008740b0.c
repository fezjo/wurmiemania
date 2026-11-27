// 008740b0 FUN_008740b0 size=86

int * FUN_008740b0(int *param_1,char param_2,undefined4 param_3,int param_4,int param_5,
                  undefined4 *param_6)

{
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    cVar1 = extraout_DL;
  }
  (**(code **)(*param_1 + 0xc))(param_1,0);
  FUN_0087413c((int)param_1,param_6);
  param_1[4] = param_4;
  param_1[5] = param_5;
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

