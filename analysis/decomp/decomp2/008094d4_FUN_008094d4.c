// 008094d4 FUN_008094d4 size=28

byte * FUN_008094d4(byte *param_1)

{
  byte *pbVar1;
  byte bVar2;
  byte *pbVar3;
  
  pbVar1 = param_1;
  while( true ) {
    pbVar3 = pbVar1;
    pbVar1 = pbVar3 + 1;
    bVar2 = *pbVar3;
    if (bVar2 == 0) break;
    if ((0x60 < bVar2) && (bVar2 < 0x7b)) {
      *pbVar3 = bVar2 - 0x20;
    }
  }
  return param_1;
}

