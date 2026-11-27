// 008816e8 FUN_008816e8 size=124

int * FUN_008816e8(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int *extraout_ECX;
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
  FUN_0086c8f8(param_1,'\0',(int)param_3);
  iVar1 = FUN_00803d34(param_3,(int)PTR_PTR_0087c200);
  param_1[6] = iVar1;
  piVar2 = FUN_008740b0((int *)PTR_PTR_00872224,'\x01',param_1,0,0,(undefined4 *)PTR_DAT_008c3fa8);
  param_1[7] = (int)piVar2;
  *(undefined1 *)(param_1 + 10) = 0;
  param_1[8] = 0x41200000;
  param_1[9] = 0x447a0000;
  *(undefined1 *)((int)param_1 + 0x29) = 0;
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

