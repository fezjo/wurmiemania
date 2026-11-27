// 00833d14 FUN_00833d14 size=94

int * FUN_00833d14(int *param_1,char param_2,int *param_3)

{
  int *extraout_ECX;
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_00833b40(param_1,'\0',param_3);
  param_1[0x14] = DAT_00833d74;
  FUN_00839878(param_1,0x4b);
  FUN_0083989c(param_1,0x19);
  FUN_00840a90((int)param_1,'\x01');
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

