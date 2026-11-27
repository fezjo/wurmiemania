// 0086bee0 FUN_0086bee0 size=152

void FUN_0086bee0(uint param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_18 = &LAB_0086bf78;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar2 = 0;
  iVar1 = 0;
  do {
    if ((1 << ((byte)iVar1 & 0x1f) & param_1) != 0) {
      iVar2 = iVar2 + 1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 8);
  FUN_00805c1c(&local_8,(int)PTR_DAT_0086bec0,1,iVar2);
  iVar2 = 0;
  iVar1 = 0;
  do {
    if ((1 << ((byte)iVar1 & 0x1f) & param_1) != 0) {
      local_8[iVar2] = iVar1 + 0x84c0;
      iVar2 = iVar2 + 1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 8);
  iVar1 = FUN_00805a68((int)local_8);
  FUN_0086bd38(local_8,iVar1);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0086bf7f;
  puStack_18 = (undefined1 *)0x86bf77;
  FUN_00805c28(&local_8,(int)PTR_DAT_0086bec0);
  return;
}

