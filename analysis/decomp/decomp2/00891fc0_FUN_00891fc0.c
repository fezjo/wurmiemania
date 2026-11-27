// 00891fc0 FUN_00891fc0 size=115

int * FUN_00891fc0(int *param_1,char param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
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
  FUN_00819cb4(param_1,'\0',param_3);
  *(undefined1 *)((int)param_1 + 0x3e) = DAT_00892034;
  param_1[6] = 0x3f800000;
  param_1[7] = 0x3f800000;
  param_1[8] = 0x42c80000;
  param_1[9] = 0x43b40000;
  param_1[10] = 0x43b40000;
  param_1[0xb] = 0;
  param_1[0x10] = 1;
  param_1[0x12] = -1;
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

