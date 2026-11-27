// 00883710 FUN_00883710 size=117

int * FUN_00883710(int *param_1,char param_2,int *param_3)

{
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar1;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_00821a8c(param_1,'\0',param_3);
  *(undefined1 *)((int)param_1 + 0x61) = 1;
  FUN_00883d34((int)param_1);
  *(double *)(param_1 + 0x12) = (double)in_ST0;
  param_1[0x1c] = param_1[0x12];
  param_1[0x1d] = param_1[0x13];
  param_1[0xe] = 0;
  param_1[0xf] = 0x3ff00000;
  param_1[0x17] = -1;
  FUN_00883a54((int)param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),1),extraout_ECX_00);
  FUN_0088392c((int)param_1,'\x01');
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

