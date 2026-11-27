// 0083dc7c FUN_0083dc7c size=77

void FUN_0083dc7c(int param_1)

{
  BOOL BVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  *(ushort *)(param_1 + 0x54) = *(ushort *)(param_1 + 0x54) | 0x200;
  puStack_10 = &LAB_0083dcc9;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  local_8 = param_1;
  BVar1 = DestroyWindow(*(HWND *)(param_1 + 0x180));
  if (BVar1 == 0) {
    FUN_0080d93c();
  }
  *in_FS_OFFSET = uStack_14;
  *(ushort *)(local_8 + 0x54) = *(ushort *)(local_8 + 0x54) & 0xfdff;
  return;
}

