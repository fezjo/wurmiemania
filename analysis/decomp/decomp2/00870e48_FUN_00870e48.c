// 00870e48 FUN_00870e48 size=111

void FUN_00870e48(int *param_1)

{
  HDC hdc;
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_a0 [128];
  undefined4 uVar2;
  
  hdc = GetDC((HWND)0x0);
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_a0 + 0x88;
  iVar1 = GetDeviceCaps(hdc,0x58);
  *param_1 = iVar1;
  iVar1 = GetDeviceCaps(hdc,0x5a);
  param_1[1] = iVar1;
  iVar1 = GetDeviceCaps(hdc,0xc);
  param_1[2] = iVar1;
  iVar1 = GetDeviceCaps(hdc,0x18);
  param_1[3] = iVar1;
  *in_FS_OFFSET = uVar2;
  ReleaseDC((HWND)0x0,hdc);
  return;
}

