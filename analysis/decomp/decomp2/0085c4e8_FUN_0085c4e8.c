// 0085c4e8 FUN_0085c4e8 size=257

int * FUN_0085c4e8(int *param_1,char param_2,int param_3)

{
  int iVar1;
  int extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar2;
  undefined4 extraout_ECX_03;
  char extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd8;
  undefined4 in_stack_ffffffdc;
  int local_10 [2];
  char local_5;
  
  local_5 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffd8,in_stack_ffffffdc);
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  FUN_00803b54(param_1,'\0',param_3);
  param_1[2] = param_3;
  iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[3] = iVar1;
  if (param_1[2] == 0) {
    FUN_00804988(param_1 + 0xd,(undefined4 *)"Effects");
    iVar1 = FUN_00803d34(param_1,(int)PTR_PTR_0085bb74);
    param_1[1] = iVar1;
    uVar2 = extraout_ECX_02;
  }
  else {
    FUN_00819188(*(int **)(param_1[2] + 0xc),(int)param_1);
    param_1[1] = *(int *)(param_1[2] + 4);
    uVar2 = extraout_ECX_01;
  }
  iVar1 = FUN_00803b54((int *)PTR_DAT_0085ba40,'\x01',uVar2);
  param_1[0x13] = iVar1;
  iVar1 = FUN_00803b54((int *)PTR_DAT_0085ba40,'\x01',extraout_ECX_03);
  param_1[0x14] = iVar1;
  FUN_0085cd78((int)param_1,0);
  FUN_00817c4c(0,0,local_10);
  FUN_0085ce18((int)param_1,local_10);
  FUN_0085cea4((int)param_1,'\0');
  FUN_0085cee4((int)param_1,0);
  FUN_0085cef8((int)param_1,0x32);
  FUN_0085cf0c((int)param_1,10000);
  FUN_0085cf30((int)param_1,1000);
  if (local_5 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffd8;
  }
  return param_1;
}

