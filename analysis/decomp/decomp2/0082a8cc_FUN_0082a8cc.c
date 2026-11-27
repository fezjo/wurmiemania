// 0082a8cc FUN_0082a8cc size=1056

void FUN_0082a8cc(undefined4 param_1,int *param_2,int param_3,undefined1 *param_4)

{
  WORD WVar1;
  BITMAPINFO *pBVar2;
  DWORD DVar3;
  int iVar4;
  HDC pHVar5;
  HBITMAP h;
  HGDIOBJ ho;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined2 extraout_var;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_190 [128];
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uStack_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined4 uStack_c8;
  undefined1 *puStack_c4;
  undefined1 *puStack_c0;
  undefined1 local_ae [102];
  ushort local_48;
  ushort local_46;
  WORD local_44;
  WORD local_42;
  BITMAPINFO *local_40;
  int *local_3c;
  HPALETTE local_38;
  HPALETTE local_34;
  HGDIOBJ local_30;
  HBITMAP local_2c;
  byte local_25;
  DWORD local_24;
  undefined4 *local_20;
  BITMAPINFO *local_1c;
  void *local_18;
  HDC local_14;
  HDC local_10;
  int *local_c;
  undefined4 local_8;
  
  local_34 = (HPALETTE)0x0;
  local_2c = (HBITMAP)0x0;
  local_3c = (int *)0x0;
  puStack_c0 = (undefined1 *)0x82a8ff;
  local_c = param_2;
  local_8 = param_1;
  (**(code **)(*param_2 + 0xc))(param_2,&local_24,4);
  local_25 = local_24 == 0xc;
  if ((bool)local_25) {
    local_24 = 0x28;
  }
  puStack_c0 = (undefined1 *)0x82a924;
  local_40 = (BITMAPINFO *)FUN_0080273c(local_24 + 0x40c);
  puStack_c4 = &LAB_0082ade9;
  uStack_c8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c8;
  puStack_d0 = &LAB_0082adbc;
  uStack_d4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d4;
  local_1c = local_40;
  if (local_25 == 0) {
    puStack_cc = local_ae + 0xaa;
    puStack_c0 = local_ae + 0xaa;
    (**(code **)(*local_c + 0xc))(local_c,&(local_40->bmiHeader).biWidth,local_24 - 4);
    uVar7 = param_3 - local_24;
    DVar3 = (local_40->bmiHeader).biCompression;
    if ((DVar3 != 3) && (DVar3 != 0)) {
      local_3c = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',extraout_ECX);
      if (param_4 == (undefined1 *)0x0) {
        FUN_0080315c((undefined4 *)local_ae,0xe,0);
        local_ae._0_2_ = 0x4d42;
        local_ae._2_4_ = local_24 + uVar7;
        param_4 = local_ae;
      }
      (**(code **)(*local_3c + 0x10))(local_3c,param_4,0xe);
      (**(code **)(*local_3c + 0x10))(local_3c,&local_24,4);
      (**(code **)(*local_3c + 0x10))(local_3c,&(local_1c->bmiHeader).biWidth,local_24 - 4);
      FUN_0081bae8(local_3c,local_c,extraout_ECX_00,uVar7,0);
      (**(code **)(*local_3c + 0x14))(local_3c,-uVar7,CONCAT22(extraout_var,2));
      local_c = local_3c;
    }
  }
  else {
    puStack_cc = local_ae + 0xaa;
    puStack_c0 = local_ae + 0xaa;
    (**(code **)(*local_c + 0xc))(local_c,&local_48,8);
    pBVar2 = local_40;
    FUN_0080315c((undefined4 *)local_40,0x28,0);
    (pBVar2->bmiHeader).biWidth = (uint)local_48;
    (pBVar2->bmiHeader).biHeight = (uint)local_46;
    (pBVar2->bmiHeader).biPlanes = local_44;
    (pBVar2->bmiHeader).biBitCount = local_42;
    uVar7 = param_3 - 0xc;
  }
  pBVar2 = local_40;
  (local_40->bmiHeader).biSize = local_24;
  local_20 = (undefined4 *)
             ((int)&(((BITMAPINFO *)(local_1c->bmiColors + -10))->bmiHeader).biSize + local_24);
  if ((local_40->bmiHeader).biPlanes != 1) {
    FUN_00825fc0();
  }
  if ((local_24 == 0x28) &&
     (((WVar1 = (pBVar2->bmiHeader).biBitCount, WVar1 == 0x10 || (WVar1 == 0x20)) &&
      ((pBVar2->bmiHeader).biCompression == 3)))) {
    FUN_0081ba78(local_c,local_20,0xc);
    local_20 = local_20 + 3;
    uVar7 = uVar7 - 0xc;
  }
  if ((pBVar2->bmiHeader).biClrUsed == 0) {
    DVar3 = FUN_00826250((pBVar2->bmiHeader).biBitCount);
    (pBVar2->bmiHeader).biClrUsed = DVar3;
  }
  uVar8 = (uint)local_25;
  FUN_0081ba78(local_c,local_20,(pBVar2->bmiHeader).biClrUsed * (uint)(byte)(&DAT_008c27ac)[uVar8]);
  uVar7 = uVar7 - (pBVar2->bmiHeader).biClrUsed * (uint)(byte)(&DAT_008c27ac)[uVar8];
  if ((pBVar2->bmiHeader).biSizeImage == 0) {
    iVar4 = FUN_00826270((pBVar2->bmiHeader).biWidth,(uint)(pBVar2->bmiHeader).biBitCount,0x20);
    uVar8 = (pBVar2->bmiHeader).biHeight;
    uVar6 = (int)uVar8 >> 0x1f;
    (pBVar2->bmiHeader).biSizeImage = iVar4 * ((uVar8 ^ uVar6) - uVar6);
  }
  uVar8 = (pBVar2->bmiHeader).biSizeImage;
  if (uVar8 < uVar7) {
    uVar7 = uVar8;
  }
  if (local_25 != 0) {
    FUN_00826518((int)local_20);
  }
  pHVar5 = GetDC((HWND)0x0);
  local_10 = (HDC)FUN_008260e0((int)pHVar5);
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_190 + 0xb0;
  DVar3 = (local_40->bmiHeader).biCompression;
  if (((DVar3 == 0) || (DVar3 == 3)) && (DAT_008c251c == '\0')) {
    local_2c = CreateDIBSection(local_10,local_1c,0,&local_18,(HANDLE)0x0,0);
    if ((local_2c == (HBITMAP)0x0) || (local_18 == (void *)0x0)) {
      DVar3 = GetLastError();
      if (DVar3 == 0) {
        FUN_00825fc0();
      }
      else {
        FUN_0080d93c();
      }
    }
    uVar10 = *in_FS_OFFSET;
    *in_FS_OFFSET = auStackY_190 + 0xa4;
    FUN_0081ba78(local_c,local_18,uVar7);
    *in_FS_OFFSET = uVar10;
    *in_FS_OFFSET = uVar9;
    ReleaseDC((HWND)0x0,local_10);
    return;
  }
  local_14 = (HDC)0x0;
  local_18 = (void *)FUN_0080273c(uVar7);
  *in_FS_OFFSET = auStackY_190 + 0xa4;
  FUN_0081ba78(local_c,local_18,uVar7);
  pHVar5 = CreateCompatibleDC(local_10);
  local_14 = (HDC)FUN_008260e0((int)pHVar5);
  h = CreateCompatibleBitmap(local_10,1,1);
  local_30 = SelectObject(local_14,h);
  local_38 = (HPALETTE)0x0;
  DVar3 = (local_40->bmiHeader).biClrUsed;
  if (DVar3 != 0) {
    local_34 = FUN_008267d0((HGDIOBJ)0x0,local_20,DVar3);
    local_38 = SelectPalette(local_14,local_34,0);
    RealizePalette(local_14);
  }
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_190 + 0x98;
  local_2c = CreateDIBitmap(local_14,&local_1c->bmiHeader,4,local_18,local_1c,0);
  if (local_2c == (HBITMAP)0x0) {
    DVar3 = GetLastError();
    if (DVar3 == 0) {
      FUN_00825fc0();
    }
    else {
      FUN_0080d93c();
    }
  }
  *in_FS_OFFSET = uVar9;
  if (local_38 != (HPALETTE)0x0) {
    SelectPalette(local_14,local_38,-1);
  }
  ho = SelectObject(local_14,local_30);
  DeleteObject(ho);
  return;
}

