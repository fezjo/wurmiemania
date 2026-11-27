// 008742b0 FUN_008742b0 size=143

int * FUN_008742b0(int *param_1,char param_2,int param_3)

{
  int *piVar1;
  int extraout_ECX;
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
  FUN_0086c8f8(param_1,'\0',param_3);
  piVar1 = FUN_008740b0((int *)PTR_PTR_00872224,'\x01',param_1,0,0,(undefined4 *)&DAT_008c3784);
  param_1[6] = (int)piVar1;
  piVar1 = FUN_008740b0((int *)PTR_PTR_00872224,'\x01',param_1,0,0,(undefined4 *)&DAT_008c3794);
  param_1[7] = (int)piVar1;
  piVar1 = FUN_0087406c((int *)PTR_PTR_00872224,'\x01',(int)param_1);
  param_1[9] = (int)piVar1;
  piVar1 = FUN_0087406c((int *)PTR_PTR_00872224,'\x01',(int)param_1);
  param_1[8] = (int)piVar1;
  *(undefined1 *)((int)param_1 + 0x29) = 0;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

