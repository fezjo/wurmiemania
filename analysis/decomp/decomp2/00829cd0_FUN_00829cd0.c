// 00829cd0 FUN_00829cd0 size=104

int * FUN_00829cd0(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe4;
  undefined4 in_stack_ffffffe8;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe4,in_stack_ffffffe8);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_00827260(param_1,'\0',param_3);
  param_1[0xd] = 0x20000000;
  iVar1 = FUN_00803b54((int *)PTR_PTR_00823e3c,'\x01',extraout_ECX_00);
  param_1[10] = iVar1;
  FUN_00829228(iVar1);
  if (DAT_008c251c != '\0') {
    (**(code **)(*param_1 + 0x6c))(param_1,1);
  }
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

