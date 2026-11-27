// 0081acf0 FUN_0081acf0 size=128

void FUN_0081acf0(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_1c = &LAB_0081ad8d;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_24 = (undefined1 *)0x81ad18;
  local_8 = param_1;
  FUN_0081a5d0(param_1);
  puStack_28 = &LAB_0081ad70;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  iVar1 = (**(code **)*param_2)();
  iVar2 = FUN_0081b84c(param_2);
  FUN_00804a24(&local_c,(undefined4 *)0x0,iVar1 - iVar2);
  (**(code **)(*param_2 + 0xc))(param_2,local_c,iVar1 - iVar2);
  (**(code **)(*local_8 + 0x2c))(local_8,local_c);
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0081ad77;
  puStack_28 = (undefined1 *)0x81ad6f;
  FUN_0081a68c(local_8);
  return;
}

