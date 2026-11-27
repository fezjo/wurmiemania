// 00851614 FUN_00851614 size=116

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00851614(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int *extraout_ECX;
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
  FUN_0083c5b4(param_1,'\0',param_3);
  param_1[0x14] = param_1[0x14] | _DAT_00851688;
  piVar1 = FUN_00850a90((int *)PTR_PTR_0084e814,'\x01',(int)param_1,0);
  param_1[0x82] = (int)piVar1;
  piVar1 = FUN_00850a90((int *)PTR_PTR_0084e814,'\x01',(int)param_1,1);
  param_1[0x83] = (int)piVar1;
  *(undefined1 *)(param_1 + 0x84) = 1;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

