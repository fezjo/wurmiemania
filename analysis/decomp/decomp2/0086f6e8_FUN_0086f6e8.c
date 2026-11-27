// 0086f6e8 FUN_0086f6e8 size=250

void FUN_0086f6e8(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_138;
  undefined1 *puStack_134;
  undefined1 *puStack_130;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  byte local_118 [256];
  uint *local_18;
  int *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_124 = local_118 + 0x114;
  local_18 = (uint *)0x0;
  puStack_128 = &LAB_0086f7ff;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  puStack_130 = (undefined1 *)0x86f718;
  local_c = param_2;
  local_8 = param_1;
  local_14 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',0);
  puStack_134 = &LAB_0086f7e2;
  uStack_138 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_138;
  puStack_130 = local_118 + 0x114;
  FUN_0081fef8(local_c,*(int *)(*(int *)(local_8 + 8) + 8),extraout_ECX);
  iVar3 = *(int *)(*(int *)(local_8 + 8) + 8);
  if (-1 < iVar3 + -1) {
    local_10 = 0;
    do {
      piVar1 = (int *)FUN_00819334(*(undefined4 **)(local_8 + 8),local_10);
      iVar2 = FUN_00803acc(piVar1);
      iVar2 = FUN_00819390((int)local_14,iVar2);
      if (iVar2 < 0) {
        FUN_00803ad4(*piVar1,local_118);
        FUN_00804b98((int *)&local_18,local_118);
        FUN_00821738(local_c,local_18);
        iVar2 = FUN_00803acc(piVar1);
        FUN_00819188(local_14,iVar2);
      }
      else {
        FUN_0081fef8(local_c,iVar2,extraout_ECX_00);
      }
      (**(code **)(*piVar1 + 0x10))(piVar1,local_c);
      local_10 = local_10 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  *in_FS_OFFSET = uStack_138;
  puStack_130 = &LAB_0086f7e9;
  puStack_134 = (undefined1 *)0x86f7e1;
  FUN_00803b84(local_14);
  return;
}

