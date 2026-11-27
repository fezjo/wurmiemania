// 008499f8 FUN_008499f8 size=121

int * FUN_008499f8(int *param_1,char param_2,int *param_3)

{
  uint uVar1;
  int iVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_00821a8c(param_1,'\0',param_3);
  *(undefined1 *)((int)param_1 + 0x3e) = 1;
  *(undefined1 *)((int)param_1 + 0x39) = 1;
  *(undefined1 *)((int)param_1 + 0x3b) = 2;
  *(undefined1 *)(param_1 + 0xf) = 2;
  uVar1 = FUN_008494e4();
  *(short *)(param_1 + 0x14) = (short)uVar1;
  param_1[0x10] = -1;
  iVar2 = FUN_00803b54((int *)PTR_DAT_00846a94,'\x01',extraout_ECX_00);
  param_1[0x1e] = iVar2;
  *(int **)(iVar2 + 0xc) = param_1;
  *(undefined1 **)(iVar2 + 8) = &LAB_0084c408;
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

