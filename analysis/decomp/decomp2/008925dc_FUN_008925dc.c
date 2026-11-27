// 008925dc FUN_008925dc size=126

int * FUN_008925dc(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int *extraout_ECX;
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
  FUN_00821a8c(param_1,'\0',param_3);
  piVar1 = FUN_0089256c((int *)PTR_PTR_00891480,'\x01',(int)param_1);
  param_1[0x13] = (int)piVar1;
  param_1[0xd] = 0x3f800000;
  param_1[0x15] = 0xac44;
  param_1[0x14] = 8;
  param_1[0x16] = 0x41200000;
  param_1[0x1b] = -0xeb60d36;
  param_1[0x17] = 0x3f800000;
  param_1[0x18] = 0x3f800000;
  param_1[0x19] = 0x3f800000;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

