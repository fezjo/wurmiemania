// 0085d908 FUN_0085d908 size=113

int * FUN_0085d908(int *param_1,char param_2,int param_3)

{
  int *piVar1;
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
  param_1[0x80b] = param_3;
  FUN_00819188(*(int **)(param_3 + 0x34),(int)param_1);
  piVar1 = FUN_0085d84c((int *)PTR_PTR_0085bb74,'\x01',(int)param_1);
  param_1[0x80c] = (int)piVar1;
  *(undefined1 *)(param_1 + 0x80d) = 1;
  *(undefined1 *)(param_1 + 1) = 1;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

