// 00889630 FUN_00889630 size=123

int * FUN_00889630(int *param_1,char param_2,int *param_3)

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
  FUN_0087f27c(param_1,'\0',param_3);
  piVar1 = FUN_0087406c((int *)PTR_PTR_00872224,'\x01',(int)param_1);
  param_1[0x26] = (int)piVar1;
  FUN_0087413c((int)piVar1,(undefined4 *)PTR_DAT_008c4110);
  *(undefined2 *)(param_1 + 0x27) = 0xffff;
  *(undefined1 *)(param_1 + 0x29) = 0;
  param_1[0x28] = 0x3f800000;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

