// 00824e5c FUN_00824e5c size=386

void FUN_00824e5c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  HFONT pHVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined *local_50;
  undefined *local_4c;
  undefined *local_48;
  LOGFONTA local_44;
  LONG local_8;
  
  puStack_58 = (undefined1 *)&(&local_44)[1].lfWidth;
  local_50 = (undefined *)0x0;
  local_4c = (undefined *)0x0;
  local_48 = (undefined *)0x0;
  puStack_5c = &LAB_00824fe5;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  local_8 = *(int *)(param_1 + 0x10);
  if (*(int *)(local_8 + 8) != 0) {
    *in_FS_OFFSET = uStack_60;
    puStack_58 = &LAB_00824fec;
    puStack_5c = (undefined1 *)0x824fe4;
    FUN_00804958((int *)&local_50,3);
    return;
  }
  puStack_64 = (undefined1 *)0x824e9b;
  FUN_008241a0(DAT_008c58d8);
  puStack_68 = &LAB_00824fbd;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  if (*(int *)(local_8 + 8) == 0) {
    local_44.lfHeight = *(LONG *)(local_8 + 0x14);
    local_44.lfWidth = 0;
    local_44.lfEscapement = 0;
    local_44.lfOrientation = 0;
    if ((*(byte *)(local_8 + 0x19) & 1) == 0) {
      local_44.lfWeight = 400;
    }
    else {
      local_44.lfWeight = 700;
    }
    local_44.lfItalic = (*(byte *)(local_8 + 0x19) & 2) != 0;
    local_44.lfUnderline = (*(byte *)(local_8 + 0x19) & 4) != 0;
    local_44.lfStrikeOut = (*(byte *)(local_8 + 0x19) & 8) != 0;
    local_44.lfCharSet = *(BYTE *)(local_8 + 0x1a);
    puStack_64 = (undefined1 *)&(&local_44)[1].lfWidth;
    FUN_00804b98((int *)&local_48,(byte *)(local_8 + 0x1b));
    iVar1 = FUN_00808a98(local_48,"Default");
    if (iVar1 == 0) {
      FUN_00804b98((int *)&local_4c,(byte *)s_MS_Sans_Serif_008c24fb);
      FUN_00809380(local_44.lfFaceName,local_4c);
    }
    else {
      FUN_00804b98((int *)&local_50,(byte *)(local_8 + 0x1b));
      FUN_00809380(local_44.lfFaceName,local_50);
    }
    local_44.lfQuality = '\0';
    local_44.lfOutPrecision = '\0';
    local_44.lfClipPrecision = '\0';
    uVar2 = FUN_00825140(param_1);
    if ((char)uVar2 == '\x01') {
      local_44.lfPitchAndFamily = '\x02';
    }
    else if ((char)uVar2 == '\x02') {
      local_44.lfPitchAndFamily = '\x01';
    }
    else {
      local_44.lfPitchAndFamily = '\0';
    }
    pHVar3 = CreateFontIndirectA(&local_44);
    *(HFONT *)(local_8 + 8) = pHVar3;
  }
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = (undefined1 *)0x824fc4;
  puStack_68 = (undefined1 *)0x824fbc;
  FUN_008241ac(DAT_008c58d8);
  return;
}

