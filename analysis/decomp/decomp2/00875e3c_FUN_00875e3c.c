// 00875e3c FUN_00875e3c size=147

void FUN_00875e3c(int *param_1,uint *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_118 = local_108 + 0x104;
  local_8 = (uint *)0x0;
  puStack_11c = &LAB_00875ecf;
  uStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_120;
  uVar2 = param_2 == (uint *)0x0;
  if (!(bool)uVar2) {
    FUN_00803ad4(*(int *)param_1[9],local_108);
    FUN_00804b98(&local_8,local_108);
    FUN_00804d40(local_8,param_2);
    if (!(bool)uVar2) {
      FUN_00803b84((int *)param_1[9]);
      iVar1 = FUN_00873f78(param_2);
      iVar1 = (**(code **)(iVar1 + 0xc))(iVar1,1,param_1);
      param_1[9] = iVar1;
      *(int **)(iVar1 + 0x24) = param_1;
      *(undefined1 **)(iVar1 + 0x20) = &LAB_008770ac;
      FUN_00875d98(param_1);
    }
  }
  *in_FS_OFFSET = uStack_120;
  puStack_118 = &LAB_00875ed6;
  puStack_11c = (undefined1 *)0x875ece;
  FUN_00804934(&local_8);
  return;
}

