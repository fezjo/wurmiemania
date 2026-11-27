// 0080d314 FUN_0080d314 size=338

void FUN_0080d314(void)

{
  LCID LVar1;
  undefined4 uVar2;
  int iVar3;
  CHAR *pCVar4;
  WORD *pWVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined1 uVar8;
  WORD local_19a [129];
  CHAR local_98 [148];
  
  pCVar4 = local_98 + 0x94;
  DAT_008c5740 = 0x409;
  DAT_008c5744 = 9;
  DAT_008c5748 = 1;
  LVar1 = GetThreadLocale();
  if (LVar1 != 0) {
    DAT_008c5740 = LVar1;
  }
  if ((ushort)LVar1 != 0) {
    DAT_008c5744 = (uint)((ushort)LVar1 & 0x3ff);
    DAT_008c5748 = (LVar1 & 0xffff) >> 10;
  }
  puVar6 = &DAT_0080d468;
  puVar7 = &DAT_008c213c;
  for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  if (DAT_008c20f4 == 2) {
    uVar2 = FUN_0080d2fc();
    uVar8 = (char)uVar2 == '\0';
    if ((bool)uVar8) {
      FUN_0080d29c();
      FUN_008036a8((char *)&DAT_008c213c,"",CONCAT31((int3)((uint)pCVar4 >> 8),0x20));
      DAT_008c574c = !(bool)uVar8;
      if ((bool)DAT_008c574c) {
        DAT_008c574d = 0;
      }
      else {
        iVar3 = 0x80;
        pCVar4 = local_98;
        do {
          *pCVar4 = (CHAR)iVar3;
          iVar3 = iVar3 + 1;
          pCVar4 = pCVar4 + 1;
        } while (iVar3 != 0x100);
        GetStringTypeExA(DAT_008c5740,2,local_98,0x80,local_19a);
        iVar3 = 0x80;
        pWVar5 = local_19a;
        do {
          if (*pWVar5 == 2) {
            DAT_008c574d = *pWVar5 == 2;
            return;
          }
          pWVar5 = pWVar5 + 1;
          iVar3 = iVar3 + -1;
          DAT_008c574d = 0;
        } while (iVar3 != 0);
      }
    }
    else {
      DAT_008c574d = 0;
      DAT_008c574c = 0;
    }
  }
  else {
    iVar3 = GetSystemMetrics(0x4a);
    DAT_008c574d = iVar3 != 0;
    iVar3 = GetSystemMetrics(0x2a);
    DAT_008c574c = iVar3 != 0;
    if ((bool)DAT_008c574c) {
      FUN_0080d29c();
    }
  }
  return;
}

