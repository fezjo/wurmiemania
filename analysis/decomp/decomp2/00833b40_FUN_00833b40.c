// 00833b40 FUN_00833b40 size=81

int * FUN_00833b40(int *param_1,char param_2,int *param_3)

{
  int *extraout_ECX;
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_0083c5b4(param_1,'\0',param_3);
  if ((PTR_DAT_008c4104[0xc] != '\0') && (*(int *)PTR_DAT_008c40f0 == 2)) {
    *(undefined1 *)(param_1 + 0x61) = 0;
  }
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

