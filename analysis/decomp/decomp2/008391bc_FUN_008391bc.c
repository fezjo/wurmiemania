// 008391bc FUN_008391bc size=207

int * FUN_008391bc(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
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
  FUN_00821a8c(param_1,'\0',param_3);
  param_1[0xf] = (int)param_1;
  param_1[0xe] = *(int *)(*param_1 + 0x74);
  param_1[0x14] = DAT_0083928c;
  piVar1 = FUN_00824c74((int *)PTR_PTR_00823500,'\x01',extraout_ECX_00);
  param_1[0x1a] = (int)piVar1;
  piVar1[3] = (int)param_1;
  piVar1[2] = (int)FUN_0083a15c;
  *(undefined1 *)((int)param_1 + 0x61) = DAT_00839290;
  piVar1 = FUN_00838cdc((int *)PTR_PTR_008356a0,'\x01',(int)param_1);
  param_1[0x1d] = (int)piVar1;
  piVar1[7] = (int)param_1;
  piVar1[6] = (int)&LAB_0083b014;
  param_1[0x1c] = -0xfffffb;
  *(undefined1 *)((int)param_1 + 0x57) = 1;
  *(undefined1 *)(param_1 + 0x16) = 1;
  *(undefined1 *)((int)param_1 + 0x59) = 1;
  *(undefined1 *)((int)param_1 + 0x5a) = 1;
  *(undefined1 *)((int)param_1 + 0x9a) = 1;
  *(undefined1 *)(param_1 + 0x18) = 1;
  *(undefined1 *)((int)param_1 + 0x5e) = 0;
  *(undefined2 *)((int)param_1 + 0x7a) = 0xfff4;
  param_1[0x2e] = (int)PTR_PTR_00850150;
  *(undefined1 *)(param_1 + 0x54) = 1;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

