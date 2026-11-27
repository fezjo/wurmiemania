// 0086d8f8 FUN_0086d8f8 size=129

int * FUN_0086d8f8(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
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
  FUN_00803b54(param_1,'\0',param_3);
  param_1[1] = 0x20;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  *(undefined1 *)((int)param_1 + 0x1d) = DAT_0086d97c;
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[0xc] = iVar1;
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_01);
  param_1[0xd] = iVar1;
  *(undefined1 *)(param_1 + 0xe) = 0;
  FUN_0086e720(DAT_008c86c0,(int)param_1);
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

