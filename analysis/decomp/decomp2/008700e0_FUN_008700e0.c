// 008700e0 FUN_008700e0 size=98

int * FUN_008700e0(int *param_1,char param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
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
  FUN_00803b54(param_1,'\0',param_3);
  piVar1 = FUN_0086a79c((int *)PTR_PTR_008698f4,'\x01',extraout_ECX_00);
  param_1[1] = (int)piVar1;
  piVar1 = FUN_0086aa50((int *)PTR_PTR_00869a48,'\x01',extraout_ECX_01);
  param_1[2] = (int)piVar1;
  piVar1 = FUN_0086aa50((int *)PTR_PTR_00869a48,'\x01',extraout_ECX_02);
  param_1[3] = (int)piVar1;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

