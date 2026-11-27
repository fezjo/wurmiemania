// 00889ed0 FUN_00889ed0 size=106

int * FUN_00889ed0(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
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
  FUN_00889aa0(param_1,'\0',param_3);
  param_1[0x32] = 10;
  *(undefined1 *)(param_1 + 0x33) = 0;
  piVar1 = FUN_0086ab7c((int *)PTR_PTR_00869af0,'\x01',extraout_ECX_00);
  param_1[0x36] = (int)piVar1;
  param_1[0x34] = 0;
  param_1[0x35] = 0x42480000;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

