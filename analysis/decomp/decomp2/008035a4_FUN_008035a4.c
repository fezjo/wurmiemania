// 008035a4 FUN_008035a4 size=209

uint FUN_008035a4(byte *param_1,int *param_2)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  byte bVar5;
  byte *pbVar6;
  byte *pbVar7;
  int iVar8;
  
  pbVar7 = (byte *)0x0;
  if (param_1 == (byte *)0x0) {
LAB_0080361a:
    uVar2 = 0;
    pbVar7 = pbVar7 + 1;
  }
  else {
    uVar2 = 0;
    pbVar7 = param_1;
    do {
      pbVar6 = pbVar7;
      bVar4 = *pbVar6;
      pbVar7 = pbVar6 + 1;
    } while (bVar4 == 0x20);
    bVar1 = false;
    if (bVar4 == 0x2d) {
      bVar1 = true;
LAB_0080362a:
      bVar4 = *pbVar7;
      pbVar7 = pbVar6 + 2;
    }
    else if (bVar4 == 0x2b) goto LAB_0080362a;
    if (((bVar4 == 0x24) || (bVar4 == 0x78)) || (bVar4 == 0x58)) {
LAB_0080362f:
      bVar4 = *pbVar7;
      pbVar7 = pbVar7 + 1;
      uVar3 = uVar2;
      if (bVar4 != 0) {
        do {
          if (0x60 < bVar4) {
            bVar4 = bVar4 - 0x20;
          }
          bVar5 = bVar4 - 0x30;
          uVar2 = uVar3;
          if (9 < bVar5) {
            if (5 < (byte)(bVar4 + 0xbf)) goto LAB_00803623;
            bVar5 = bVar4 - 0x37;
          }
          if (0xfffffff < uVar3) goto LAB_00803623;
          uVar3 = uVar3 * 0x10 + (uint)bVar5;
          bVar4 = *pbVar7;
          pbVar7 = pbVar7 + 1;
        } while (bVar4 != 0);
        if (bVar1) {
          uVar3 = -uVar3;
        }
LAB_0080366c:
        iVar8 = 0;
        goto LAB_0080366f;
      }
      goto LAB_0080361a;
    }
    if (bVar4 != 0x30) {
      if (bVar4 != 0) goto LAB_008035f6;
      goto LAB_00803623;
    }
    bVar4 = *pbVar7;
    pbVar7 = pbVar7 + 1;
    if ((bVar4 == 0x78) || (bVar4 == 0x58)) goto LAB_0080362f;
    while (bVar4 != 0) {
LAB_008035f6:
      if ((9 < (byte)(bVar4 - 0x30)) || (0xccccccc < uVar2)) goto LAB_00803623;
      uVar2 = uVar2 * 10 + (uint)(byte)(bVar4 - 0x30);
      bVar4 = *pbVar7;
      pbVar7 = pbVar7 + 1;
    }
    if (bVar1) {
      uVar3 = -uVar2;
      if ((uVar3 == 0 || 0 < (int)uVar2) || (uVar2 = uVar3, (int)uVar3 < 0)) goto LAB_0080366c;
    }
    else {
      uVar3 = uVar2;
      if (-1 < (int)uVar2) goto LAB_0080366c;
    }
  }
LAB_00803623:
  iVar8 = (int)pbVar7 - (int)param_1;
  uVar3 = uVar2;
LAB_0080366f:
  *param_2 = iVar8;
  return uVar3;
}

