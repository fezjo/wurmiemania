// 0084cd10 FUN_0084cd10 size=156

int * FUN_0084cd10(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int iVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  DWORD extraout_ECX_01;
  char extraout_DL;
  char cVar3;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  piVar1 = FUN_008499f8((int *)PTR_PTR_00848504,'\x01',param_1);
  param_1[0xd] = (int)piVar1;
  piVar1[0x21] = (int)param_1;
  piVar1[0x20] = *(int *)(*param_1 + 0x38);
  piVar1[0x1c] = (int)param_1;
  iVar2 = FUN_00803b54((int *)PTR_DAT_00846a94,'\x01',extraout_ECX_00);
  param_1[0x11] = iVar2;
  *(int **)(iVar2 + 0xc) = param_1;
  *(undefined1 **)(iVar2 + 8) = &LAB_0084d628;
  *(undefined1 *)((int)param_1 + 0x41) = 1;
  FUN_00821a8c(param_1,'\0',param_3);
  iVar2 = param_1[0xd];
  *(undefined1 *)(iVar2 + 0x3b) = 0;
  *(undefined1 *)(iVar2 + 0x3c) = 0;
  FUN_0084da3c(param_1,extraout_EDX,extraout_ECX_01);
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffdc;
  }
  return param_1;
}

