// 008279dc FUN_008279dc size=125

int * FUN_008279dc(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
  param_1[1] = iVar1;
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[2] = iVar1;
  FUN_00827a88((int)param_1,CONCAT22(extraout_var,3),(int)PTR_PTR_00823d5c);
  FUN_00827a88((int)param_1,CONCAT22(extraout_var_00,0xe),(int)PTR_PTR_00823d5c);
  FUN_00827a88((int)param_1,CONCAT22(extraout_var_01,2),(int)PTR_PTR_00823e9c);
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

