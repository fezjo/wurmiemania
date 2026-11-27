// 00824c74 FUN_00824c74 size=84

int * FUN_00824c74(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    cVar2 = extraout_DL;
  }
  DAT_008c24f0 = 0;
  iVar1 = FUN_008241b8(DAT_008c58d8,(byte *)&DAT_008c24f0);
  param_1[4] = iVar1;
  param_1[6] = -0xfffff8;
  param_1[7] = DAT_008c5894;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

