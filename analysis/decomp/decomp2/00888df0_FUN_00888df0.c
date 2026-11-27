// 00888df0 FUN_00888df0 size=97

int * FUN_00888df0(int *param_1,char param_2,int param_3)

{
  int *piVar1;
  int extraout_ECX;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_0086c8f8(param_1,'\0',param_3);
  param_1[7] = 0;
  param_1[8] = 0x43000000;
  param_1[9] = 0x3f800000;
  piVar1 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,1,(undefined4 *)PTR_DAT_008c3d50);
  param_1[10] = (int)piVar1;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

