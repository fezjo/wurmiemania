// 0087f454 FUN_0087f454 size=111

int * FUN_0087f454(int *param_1,char param_2,int *param_3)

{
  undefined4 uVar1;
  int *extraout_ECX;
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
  uVar1 = FUN_00803d10(param_3,(int)PTR_PTR_0087bdc8);
  if ((char)uVar1 == '\0') {
    FUN_00804914("Assertion failure");
  }
  FUN_0087c9c0(param_1,'\0',param_3);
  *(byte *)(param_1 + 0xf) = *(byte *)(param_1 + 0xf) | DAT_0087f510;
  param_1[0x17] = (int)param_3;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

