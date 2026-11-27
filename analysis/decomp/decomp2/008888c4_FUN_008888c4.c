// 008888c4 FUN_008888c4 size=95

int * FUN_008888c4(int *param_1,char param_2,int *param_3)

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
  FUN_0087f27c(param_1,'\0',param_3);
  *(byte *)(param_1 + 0xf) = *(byte *)(param_1 + 0xf) | DAT_00888924;
  param_1[0x29] = 0x3f800000;
  param_1[0x26] = 0x3f800000;
  param_1[0x27] = 0x3f800000;
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

