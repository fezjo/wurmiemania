// 008701d8 FUN_008701d8 size=163

int * FUN_008701d8(int *param_1,char param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  piVar1 = FUN_0086ac4c((int *)PTR_PTR_00869b94,'\x01',param_3);
  param_1[4] = (int)piVar1;
  piVar1 = FUN_0086aa50((int *)PTR_PTR_00869a48,'\x01',extraout_ECX_00);
  param_1[5] = (int)piVar1;
  piVar1 = FUN_0086a574((int *)PTR_PTR_00869830,'\x01',extraout_ECX_01);
  param_1[6] = (int)piVar1;
  piVar1 = FUN_0086aa50((int *)PTR_PTR_00869a48,'\x01',extraout_ECX_02);
  param_1[2] = (int)piVar1;
  piVar1 = FUN_0086aa50((int *)PTR_PTR_00869a48,'\x01',extraout_ECX_03);
  param_1[3] = (int)piVar1;
  *(char *)(param_1 + 1) = (char)param_3;
  piVar1 = FUN_0086aa50((int *)PTR_PTR_00869a48,'\x01',extraout_ECX_04);
  param_1[7] = (int)piVar1;
  piVar1 = FUN_0086a574((int *)PTR_PTR_00869830,'\x01',extraout_ECX_05);
  param_1[8] = (int)piVar1;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

