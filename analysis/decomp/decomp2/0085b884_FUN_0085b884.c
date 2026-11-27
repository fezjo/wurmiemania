// 0085b884 FUN_0085b884 size=108

int * FUN_0085b884(int *param_1,char param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int extraout_ECX;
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
  FUN_00803b54(param_1,'\0',param_3);
  param_1[1] = param_3;
  param_1[2] = *(int *)(param_3 + 0x38);
  param_1[3] = *(int *)(param_3 + 0x3c);
  iVar1 = param_1[1];
  *(int **)(iVar1 + 0x3c) = param_1;
  *(undefined1 **)(iVar1 + 0x38) = &LAB_0085b924;
  param_1[4] = param_4;
  param_1[5] = param_5;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

