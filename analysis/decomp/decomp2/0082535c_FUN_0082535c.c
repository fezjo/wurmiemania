// 0082535c FUN_0082535c size=144

undefined4 FUN_0082535c(int param_1)

{
  HPEN pHVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  LOGPEN local_18;
  undefined4 local_8;
  
  local_8 = *(int *)(param_1 + 0x10);
  if (*(int *)(local_8 + 8) != 0) {
    return *(undefined4 *)(local_8 + 8);
  }
  puStack_1c = (undefined1 *)0x82537b;
  FUN_008241a0(DAT_008c58dc);
  puStack_20 = &LAB_008253e2;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (*(int *)(local_8 + 8) == 0) {
    local_18.lopnStyle = (UINT)*(ushort *)(&DAT_008c2760 + (uint)*(byte *)(local_8 + 0x1c) * 2);
    local_18.lopnWidth.x = *(LONG *)(local_8 + 0x18);
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_18.lopnColor = FUN_00824988(*(uint *)(local_8 + 0x14));
    pHVar1 = CreatePenIndirect(&local_18);
    *(HPEN *)(local_8 + 8) = pHVar1;
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x8253e9;
  puStack_20 = (undefined1 *)0x8253e1;
  uVar2 = FUN_008241ac(DAT_008c58dc);
  return uVar2;
}

