// 0085e9dc FUN_0085e9dc size=164

int * FUN_0085e9dc(int *param_1,char param_2,int param_3)

{
  int extraout_ECX;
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
  FUN_0085d908(param_1,'\0',param_3);
  *(undefined1 *)(param_1 + 0x854) = 1;
  param_1[0x85a] = 0;
  FUN_0085eebc((int)param_1,0,0x32);
  FUN_0085eebc((int)param_1,4,0x32);
  FUN_0085eebc((int)param_1,8,0x32);
  FUN_0085ef34((int)param_1,0,1000);
  FUN_0085ef34((int)param_1,4,1000);
  FUN_0085ef34((int)param_1,8,1000);
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

