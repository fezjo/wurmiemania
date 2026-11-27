// 0082449c FUN_0082449c size=157

void FUN_0082449c(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  local_8 = 0;
  puStack_18 = (undefined1 *)0x8244b3;
  puVar1 = (undefined4 *)FUN_00819724(DAT_008c58e4);
  puStack_1c = &LAB_00824539;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  while (local_8 < (int)puVar1[2]) {
    iVar3 = FUN_00819334(puVar1,local_8);
    FUN_00825a2c(iVar3);
    local_8 = local_8 + 1;
    FUN_00825d08(iVar3);
  }
  FUN_00824430(DAT_008c58dc);
  FUN_00824430(DAT_008c58e0);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00824540;
  if (-1 < local_8 + -1) {
    iVar3 = 0;
    do {
      puStack_1c = (undefined1 *)0x824525;
      iVar2 = FUN_00819334(puVar1,iVar3);
      puStack_1c = (undefined1 *)0x82452a;
      FUN_00825be0(iVar2);
      iVar3 = iVar3 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  puStack_1c = (undefined1 *)0x824538;
  FUN_00819788(DAT_008c58e4);
  return;
}

