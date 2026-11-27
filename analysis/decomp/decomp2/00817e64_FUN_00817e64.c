// 00817e64 FUN_00817e64 size=122

int * FUN_00817e64(int *param_1,char param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  int extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_00803b54(param_1,'\0',param_3);
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[1] = iVar1;
  iVar1 = FUN_00803b54((int *)PTR_PTR_00817058,'\x01',extraout_ECX_01);
  param_1[2] = iVar1;
  piVar2 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_02);
  param_1[3] = (int)piVar2;
  FUN_00819188(piVar2,param_3);
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffdc;
  }
  return param_1;
}

