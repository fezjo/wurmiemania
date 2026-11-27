// 008521ec FUN_008521ec size=202

void FUN_008521ec(int *param_1,char param_2)

{
  int iVar1;
  undefined1 *puVar2;
  bool bVar3;
  byte extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  byte local_9;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)0x8521f7;
  local_8 = FUN_00803f50(param_1,param_2);
  local_9 = extraout_DL;
  if ((*(byte *)(local_8 + 7) & 8) == 0) {
    puStack_10 = (undefined1 *)0x852212;
    (**(code **)(**(int **)PTR_DAT_008c40c0 + 0x14))();
  }
  puStack_14 = &LAB_008522b6;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if ((char)local_8[0x8d] != '\0') {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_8 + 0xd8))();
  }
  FUN_00854b10((int)local_8,'\0');
  bVar3 = FUN_00840b60((int)local_8);
  if (bVar3) {
    (**(code **)(*local_8 + 0xac))();
  }
  FUN_00857324(DAT_008c5be0,(int)local_8);
  FUN_00803b84((int *)local_8[0x8e]);
  FUN_00803b84((int *)local_8[0x90]);
  FUN_0080de98(local_8 + 0xbc);
  FUN_0085168c(local_8,local_9 & 0xfc);
  puVar2 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_008522bd;
  iVar1 = **(int **)PTR_DAT_008c40c0;
  puStack_14 = (undefined1 *)0x8522b5;
  (**(code **)(iVar1 + 0x18))(*(int **)PTR_DAT_008c40c0,iVar1,puVar2);
  return;
}

