// 0088d998 FUN_0088d998 size=228

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088d998(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_c = 0;
  piVar3 = (int *)(param_4 + -4);
  puStack_28 = &LAB_0088da7c;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uVar2 = 0;
  while( true ) {
    iVar1 = FUN_00804bf4(*piVar3);
    if ((iVar1 < param_1) || (*(char *)(*piVar3 + -1 + param_1) == '\r')) break;
    param_1 = param_1 + 1;
    uVar2 = uVar2 + 1;
  }
  if (*(char *)(param_4 + 0x18) == '\0') {
    local_8 = 0.0;
  }
  else if (*(char *)(param_4 + 0x18) == '\x01') {
    FUN_00804e54(*piVar3,param_1 - uVar2,uVar2,&local_c);
    local_10 = FUN_0088d550(*(int *)(param_4 + -8),local_c);
    local_10 = -local_10;
    local_8 = (float)local_10;
  }
  else {
    FUN_00804e54(*piVar3,param_1 - uVar2,uVar2,&local_14);
    local_10 = FUN_0088d550(*(int *)(param_4 + -8),local_14);
    local_10 = -local_10;
    local_10 = FUN_00861854();
    local_8 = (float)local_10;
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0088da83;
  puStack_28 = (undefined1 *)0x88da73;
  FUN_00804934(&local_14);
  puStack_28 = (undefined1 *)0x88da7b;
  FUN_00804934(&local_c);
  return;
}

