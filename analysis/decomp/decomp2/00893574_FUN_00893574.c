// 00893574 FUN_00893574 size=308

int * FUN_00893574(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  char extraout_DL;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd0;
  undefined4 in_stack_ffffffd4;
  undefined4 local_18 [4];
  char local_5;
  
  local_5 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffd0,in_stack_ffffffd4);
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  FUN_00821a8c(param_1,'\0',param_3);
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[0xc] = iVar1;
  FUN_0086c830((int)param_1,extraout_EDX,extraout_ECX_01);
  FUN_0085f96c(local_18,extraout_EDX_00,extraout_ECX_02,0,0,0x3f000000,0);
  piVar2 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,2,local_18);
  param_1[0xe] = (int)piVar2;
  piVar2 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,2,(undefined4 *)PTR_DAT_008c3ccc);
  param_1[0xf] = (int)piVar2;
  param_1[0x11] = 0x100;
  param_1[0x13] = 0x3f800000;
  piVar2 = FUN_0087406c((int *)PTR_PTR_00872224,'\x01',(int)param_1);
  param_1[0x1a] = (int)piVar2;
  FUN_0087413c((int)piVar2,(undefined4 *)PTR_DAT_008c3e5c);
  piVar2 = FUN_0087406c((int *)PTR_PTR_00872224,'\x01',(int)param_1);
  param_1[0x1b] = (int)piVar2;
  FUN_0087413c((int)piVar2,(undefined4 *)PTR_DAT_008c3f84);
  param_1[0x14] = 0x3f800000;
  param_1[0x15] = 0x3f5c28f6;
  param_1[0x16] = 0;
  param_1[0x12] = 3;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0x3f800000;
  param_1[0x17] = 0x3dcccccd;
  *(undefined1 *)(param_1 + 0x1e) = 0;
  *(undefined1 *)((int)param_1 + 0x79) = 0;
  *(undefined1 *)((int)param_1 + 0x7a) = 1;
  *(undefined1 *)(param_1 + 0x20) = 1;
  param_1[0x18] = 0;
  FUN_00893904((int)param_1);
  if (local_5 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffd0;
  }
  return param_1;
}

