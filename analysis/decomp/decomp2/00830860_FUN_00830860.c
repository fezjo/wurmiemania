// 00830860 FUN_00830860 size=145

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00830860(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int iVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_008419ac(param_1,'\0',param_3);
  param_1[0x14] = param_1[0x14] | _DAT_008308f4;
  piVar1 = FUN_00827b30((int *)PTR_PTR_00823bf0,'\x01',extraout_ECX_00);
  param_1[0x5a] = (int)piVar1;
  piVar1[5] = (int)param_1;
  piVar1[4] = (int)&LAB_00830ca4;
  piVar1[9] = (int)param_1;
  iVar2 = FUN_00803d98(param_1,CONCAT22(extraout_var,0xffc7));
  piVar1[8] = iVar2;
  FUN_0083989c(param_1,0x69);
  FUN_00839878(param_1,0x69);
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

