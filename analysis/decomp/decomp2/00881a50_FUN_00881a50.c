// 00881a50 FUN_00881a50 size=229

int * FUN_00881a50(int *param_1,char param_2,int param_3)

{
  int *piVar1;
  int extraout_ECX;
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
  FUN_0086c8f8(param_1,'\0',param_3);
  piVar1 = FUN_008816e8((int *)PTR_PTR_0087bf88,'\x01',param_1);
  param_1[0x4a] = (int)piVar1;
  param_1[0x44] = -0xfffff1;
  param_1[0x45] = 0x3f800000;
  piVar1 = FUN_008740b0((int *)PTR_PTR_00872224,'\x01',param_1,0,0,(undefined4 *)PTR_DAT_008c3ffc);
  param_1[0x46] = (int)piVar1;
  *(undefined1 *)((int)param_1 + 0x10f) = 1;
  *(undefined1 *)(param_1 + 0x43) = 1;
  *(undefined1 *)((int)param_1 + 0x10e) = 1;
  *(undefined1 *)(param_1 + 0x47) = 0;
  *(undefined1 *)((int)param_1 + 0x11d) = 0;
  *(undefined1 *)((int)param_1 + 0x11e) = 0;
  *(undefined1 *)((int)param_1 + 0x121) = 0;
  *(undefined1 *)((int)param_1 + 0x10d) = 0;
  piVar1 = FUN_00868be4((int *)PTR_PTR_00867fd4,'\x01',extraout_ECX_00);
  param_1[9] = (int)piVar1;
  piVar1 = FUN_0086ea70((int *)PTR_PTR_0086ea10,'\x01',extraout_ECX_01);
  param_1[6] = (int)piVar1;
  *(undefined2 *)((int)param_1 + 0x11f) = DAT_00881b38;
  FUN_0088237c((int)param_1);
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

