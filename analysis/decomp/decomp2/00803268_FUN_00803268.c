// 00803268 FUN_00803268 size=86

uint FUN_00803268(undefined *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int extraout_EDX;
  char cVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte bVar6;
  int iStack_34;
  byte abStack_30 [36];
  
  bVar6 = 0;
  iStack_34 = 0x803275;
  uVar1 = FUN_00803518(param_1);
  if ((char)uVar1 == '\x01') {
    uVar2 = 0;
  }
  else {
    cVar3 = ' ';
    pbVar4 = abStack_30;
    do {
      iStack_34 = 0x803284;
      uVar2 = FUN_008031fc(param_1);
      if ((byte)uVar2 < 0x21) {
        if ((char)(uVar2 >> 8) != '\x1a') {
          *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
        }
        break;
      }
      pbVar5 = pbVar4 + (uint)bVar6 * -2 + 1;
      *pbVar4 = (byte)uVar2;
      cVar3 = cVar3 + -1;
      pbVar4 = pbVar5;
    } while (cVar3 != '\0');
    *pbVar4 = 0;
    iStack_34 = extraout_EDX;
    uVar2 = FUN_008035a4(abStack_30,&iStack_34);
    if (iStack_34 != 0) {
      iStack_34 = 0x8032a9;
      uVar2 = FUN_008028c4(0x6a);
    }
  }
  return uVar2;
}

