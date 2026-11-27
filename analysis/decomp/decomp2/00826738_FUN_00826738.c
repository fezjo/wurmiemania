// 00826738 FUN_00826738 size=142

int FUN_00826738(int param_1)

{
  HDC hdc;
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined1 auStack_a [6];
  
  if (DAT_008c588c == (HPALETTE)0x0) {
    return param_1 & 0xffffff00;
  }
  hdc = GetDC((HWND)0x0);
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_a + -0x12;
  iVar1 = GetDeviceCaps(hdc,0x68);
  if (0xf < iVar1) {
    GetPaletteEntries(DAT_008c588c,0,8,(LPPALETTEENTRY)(param_1 + 4));
    GetPaletteEntries(DAT_008c588c,8,8,
                      (LPPALETTEENTRY)(param_1 + -0x1c + (uint)*(ushort *)(param_1 + 2) * 4));
  }
  *in_FS_OFFSET = uVar2;
  iVar1 = ReleaseDC((HWND)0x0,hdc);
  return iVar1;
}

