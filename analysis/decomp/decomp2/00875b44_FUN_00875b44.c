// 00875b44 FUN_00875b44 size=192

int * FUN_00875b44(int *param_1,char param_2,int param_3)

{
  int *piVar1;
  int extraout_ECX;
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
  FUN_0086c8f8(param_1,'\0',param_3);
  *(undefined1 *)((int)param_1 + 0x22) = 1;
  *(undefined1 *)((int)param_1 + 0x21) = DAT_00875c04;
  piVar1 = FUN_00874ca0((int *)PTR_PTR_008726e8,'\x01',param_1);
  param_1[9] = (int)piVar1;
  piVar1[9] = (int)param_1;
  piVar1[8] = (int)&LAB_008770ac;
  *(undefined1 *)(param_1 + 10) = 0;
  param_1[0xb] = 0x3f800000;
  param_1[0xc] = 0x3f800000;
  *(undefined1 *)(param_1 + 8) = 1;
  *(undefined1 *)((int)param_1 + 0x1f) = 5;
  *(undefined1 *)(param_1 + 0x14) = 0;
  param_1[0x13] = -1;
  piVar1 = FUN_0086e370((int *)PTR_PTR_0086d620,'\x01',extraout_ECX_00);
  param_1[6] = (int)piVar1;
  *(undefined1 *)(param_1 + 0xd) = 0;
  piVar1 = FUN_008740b0((int *)PTR_PTR_00872224,'\x01',param_1,0,0,(undefined4 *)&DAT_008c3764);
  param_1[0x17] = (int)piVar1;
  param_1[0x18] = 0x3e000000;
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

