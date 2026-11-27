// 00882cec FUN_00882cec size=145

int * FUN_00882cec(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int *extraout_ECX;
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
  FUN_00821a8c(param_1,'\0',param_3);
  param_1[0xd] = 0x100;
  param_1[0xe] = 0x100;
  piVar1 = FUN_00881a50((int *)PTR_PTR_0087c200,'\x01',(int)param_1);
  param_1[0xc] = (int)piVar1;
  piVar1[0x5b] = (int)param_1;
  piVar1[0x5a] = *(int *)(*param_1 + 0x30);
  piVar1[0x5d] = (int)param_1;
  piVar1[0x5c] = *(int *)(*param_1 + 0x34);
  piVar1[0x5f] = (int)param_1;
  piVar1[0x5e] = (int)&LAB_00882ee8;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

