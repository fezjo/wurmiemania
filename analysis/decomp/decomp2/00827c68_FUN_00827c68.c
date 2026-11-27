// 00827c68 FUN_00827c68 size=150

void FUN_00827c68(int *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  int *piStack_18;
  undefined4 local_8;
  
  local_8 = (int *)0x0;
  if (param_2 != (undefined4 *)0x0) {
    piStack_18 = (int *)0x827c83;
    iVar1 = FUN_00803acc(param_2);
    piStack_18 = (int *)0x827c88;
    local_8 = (int *)(**(code **)(iVar1 + 0x48))(iVar1,1);
    piStack_18 = (int *)0x827c95;
    (**(code **)(*local_8 + 8))(local_8,param_2);
    local_8[5] = (int)param_1;
    puStack_1c = (undefined1 *)0x827ca7;
    piStack_18 = local_8;
    iVar1 = FUN_00803d98(param_1,CONCAT22(extraout_var,0xfffd));
    piStack_18[4] = iVar1;
    local_8[7] = (int)param_1;
    puStack_1c = (undefined1 *)0x827cbf;
    piStack_18 = local_8;
    iVar1 = FUN_00803d98(param_1,CONCAT22((short)((uint)iVar1 >> 0x10),0xfffc));
    piStack_18[6] = iVar1;
  }
  puStack_1c = &LAB_00827cf8;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  piStack_18 = (int *)((int)register0x00000010 + -4);
  FUN_00803b84((int *)param_1[3]);
  param_1[3] = (int)local_8;
  FUN_00803d80(param_1,param_1,extraout_ECX);
  *in_FS_OFFSET = uStack_20;
  return;
}

