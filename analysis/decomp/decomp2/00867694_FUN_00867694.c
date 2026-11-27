// 00867694 FUN_00867694 size=125

int * FUN_00867694(int *param_1,char param_2,float *param_3,int param_4,float *param_5,
                  float *param_6,float *param_7)

{
  float *extraout_ECX;
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_00803b54(param_1,'\0',param_3);
  FUN_008673d8(param_3,param_4,param_1 + 1);
  FUN_008673d8(param_7,param_4,param_1 + 2);
  FUN_008673d8(param_6,param_4,param_1 + 3);
  FUN_008673d8(param_5,param_4,param_1 + 4);
  param_1[5] = param_4;
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffdc;
  }
  return param_1;
}

