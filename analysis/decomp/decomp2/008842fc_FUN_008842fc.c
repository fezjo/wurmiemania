// 008842fc FUN_008842fc size=274

HPALETTE FUN_008842fc(HDC param_1,undefined4 *param_2)

{
  LOGPALETTE *pLVar1;
  HPALETTE hPal;
  int iVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined4 local_43e [2];
  byte local_435;
  byte local_434;
  byte local_433;
  byte local_432;
  byte local_431;
  byte local_430;
  byte local_42f;
  LOGPALETTE local_416 [128];
  
  puVar7 = local_43e;
  for (iVar2 = 10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar7 = *param_2;
    param_2 = param_2 + 1;
    puVar7 = puVar7 + 1;
  }
  iVar2 = 1 << (local_435 & 0x1f);
  local_416[0].palVersion = 0x300;
  local_416[0].palNumEntries = (WORD)iVar2;
  bVar5 = ('\x01' << (local_434 & 0x1f)) - 1;
  bVar3 = ('\x01' << (local_432 & 0x1f)) - 1;
  bVar4 = ('\x01' << (local_430 & 0x1f)) - 1;
  if (-1 < iVar2 + -1) {
    uVar6 = 0;
    pLVar1 = local_416;
    do {
      pLVar1->palPalEntry[0].peRed =
           (BYTE)(((uVar6 >> (local_433 & 0x1f) & (uint)bVar5) * 0xff) / (uint)bVar5);
      pLVar1->palPalEntry[0].peGreen =
           (BYTE)(((uVar6 >> (local_431 & 0x1f) & (uint)bVar3) * 0xff) / (uint)bVar3);
      pLVar1->palPalEntry[0].peBlue =
           (BYTE)(((uVar6 >> (local_42f & 0x1f) & (uint)bVar4) * 0xff) / (uint)bVar4);
      pLVar1->palPalEntry[0].peFlags = '\0';
      uVar6 = uVar6 + 1;
      iVar2 = iVar2 + -1;
      pLVar1 = (LOGPALETTE *)pLVar1->palPalEntry;
    } while (iVar2 != 0);
  }
  hPal = CreatePalette(local_416);
  if (hPal == (HPALETTE)0x0) {
    FUN_00870dc4();
  }
  else {
    SelectPalette(param_1,hPal,0);
    RealizePalette(param_1);
  }
  return hPal;
}

