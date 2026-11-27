// 0082909c FUN_0082909c size=152

void FUN_0082909c(int *param_1)

{
  HDC hdc;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (param_1[1] == 0) {
    return;
  }
  puStack_10 = (undefined1 *)0x8290b9;
  FUN_00825a2c((int)param_1);
  puStack_14 = &LAB_00829130;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if ((HGDIOBJ)param_1[0x17] != (HGDIOBJ)0x0) {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    SelectObject((HDC)param_1[1],(HGDIOBJ)param_1[0x17]);
  }
  if ((HPALETTE)param_1[0x18] != (HPALETTE)0x0) {
    SelectPalette((HDC)param_1[1],(HPALETTE)param_1[0x18],-1);
  }
  hdc = (HDC)param_1[1];
  FUN_00825d68(param_1,0);
  DeleteDC(hdc);
  FUN_00819738(DAT_008c27a8,(int)param_1);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = (undefined1 *)0x829137;
  puStack_14 = (undefined1 *)0x82912f;
  FUN_00825be0((int)param_1);
  return;
}

