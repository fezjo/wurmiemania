// 00875744 FUN_00875744 size=97

int * FUN_00875744(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe4;
  undefined4 in_stack_ffffffe8;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe4,in_stack_ffffffe8);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
  param_1[0xd] = iVar1;
  piVar2 = FUN_0086e370((int *)PTR_PTR_0086d544,'\x01',extraout_ECX_00);
  param_1[0xe] = (int)piVar2;
  *(undefined1 *)(param_1 + 0xf) = 1;
  *(undefined1 *)(param_1 + 0xc) = 1;
  FUN_00821a8c(param_1,'\0',param_3);
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

