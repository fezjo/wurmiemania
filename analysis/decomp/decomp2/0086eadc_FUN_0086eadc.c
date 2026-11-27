// 0086eadc FUN_0086eadc size=60

void FUN_0086eadc(int param_1,uint param_2)

{
  byte *pbVar1;
  byte bVar2;
  bool bVar3;
  
  bVar2 = (byte)param_2;
  bVar3 = bVar2 < 0x1f;
  if (bVar2 < 0x20) {
    bVar3 = (*(byte *)(param_1 + 0x8c + ((int)(param_2 & 0x7f) >> 3)) >> (param_2 & 7) & 1) != 0;
  }
  if (!bVar3) {
    if (bVar2 < 0x20) {
      pbVar1 = (byte *)(param_1 + 0x8c + ((int)(param_2 & 0x7f) >> 3));
      *pbVar1 = *pbVar1 | '\x01' << (param_2 & 7);
    }
    glEnable();
  }
  return;
}

