// 00837fcc FUN_00837fcc size=718

void FUN_00837fcc(POINT *param_1)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  short sVar4;
  uint uVar5;
  int *piVar6;
  HWND pHVar7;
  HCURSOR pHVar8;
  undefined4 uVar9;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  uint uVar10;
  int *piVar11;
  byte bVar12;
  LONG LVar13;
  int iVar14;
  int local_1c;
  bool local_18 [4];
  int local_14;
  int local_10;
  
  bVar12 = 0;
  if (((DAT_008c5b78 == '\0') &&
      (uVar5 = DAT_008c5b68 - param_1->x, uVar10 = (int)uVar5 >> 0x1f,
      (int)((uVar5 ^ uVar10) - uVar10) < DAT_008c5b74)) &&
     (uVar5 = DAT_008c5b6c - param_1->y, uVar10 = (int)uVar5 >> 0x1f,
     (int)((uVar5 ^ uVar10) - uVar10) < DAT_008c5b74)) {
    return;
  }
  piVar6 = FUN_00837eac(param_1,&local_1c,*(char *)((int)DAT_008c5b58 + 0x9b),DAT_008c5b58);
  if ((DAT_008c5b78 == '\0') && (DAT_008c5b7c != (int *)0x0)) {
    iVar14 = DAT_008c5b6c;
    pHVar7 = GetDesktopWindow();
    FUN_00842244(DAT_008c5b7c,pHVar7,DAT_008c5b68,iVar14);
  }
  cVar1 = DAT_008c5b78;
  local_18[0] = *(char *)((int)DAT_008c5b58 + 0x9b) != '\0';
  if (local_18[0]) {
    DAT_008c5b78 = '\x02';
  }
  else {
    DAT_008c5b78 = '\x01';
  }
  local_18[0] = local_18[0] && cVar1 != '\0';
  if (piVar6 != (int *)DAT_008c5b5c[1]) {
    FUN_00837efc(CONCAT31((int3)((uint)DAT_008c5b5c >> 8),1));
    if (DAT_008c5b5c == (int *)0x0) {
      return;
    }
    DAT_008c5b5c[1] = (int)piVar6;
    DAT_008c5b5c[2] = local_1c;
    piVar11 = DAT_008c5b5c;
    DAT_008c5b5c[3] = param_1->x;
    piVar11[4] = param_1->y;
    FUN_00837efc(0);
    if (DAT_008c5b5c == (int *)0x0) {
      return;
    }
  }
  piVar11 = DAT_008c5b5c;
  DAT_008c5b5c[3] = param_1->x;
  piVar11[4] = param_1->y;
  if (DAT_008c5b5c[1] != 0) {
    FUN_00839c00((int *)DAT_008c5b5c[1],&param_1->x,&local_14);
    piVar11 = DAT_008c5b5c;
    DAT_008c5b5c[5] = local_14;
    piVar11[6] = local_10;
  }
  LVar13 = param_1->y;
  bVar2 = FUN_00837efc(CONCAT31((int3)((uint)LVar13 >> 8),2));
  sVar4 = (**(code **)(*DAT_008c5b5c + 4))(DAT_008c5b5c,bVar2,param_1->x,LVar13);
  if (DAT_008c5b7c != (int *)0x0) {
    if ((piVar6 == (int *)0x0) || ((*(byte *)((int)piVar6 + 0x51) & 0x20) != 0)) {
      FUN_0084222c((int)DAT_008c5b7c,sVar4);
      if (*(char *)((int)DAT_008c5b7c + 0x6a) == '\0') {
        LVar13 = param_1->y;
        pHVar7 = GetDesktopWindow();
        FUN_00842244(DAT_008c5b7c,pHVar7,param_1->x,LVar13);
      }
      else {
        FUN_0084232c((int)DAT_008c5b7c,param_1->x,param_1->y);
      }
    }
    else {
      FUN_008423a0((int)DAT_008c5b7c);
      pHVar8 = (HCURSOR)FUN_008576f4(*(int *)PTR_DAT_008c40cc,(int)sVar4);
      SetCursor(pHVar8);
    }
  }
  pHVar8 = (HCURSOR)FUN_008576f4(*(int *)PTR_DAT_008c40cc,(int)sVar4);
  SetCursor(pHVar8);
  if (DAT_008c5b78 == '\x02') {
    if (piVar6 == (int *)0x0) {
      FUN_00803d80((int *)DAT_008c5b5c[0xe],DAT_008c5b5c,param_1->x);
    }
    else {
      piVar6 = (int *)FUN_00837f38();
      DAT_008c5b5c[0x16] = (int)piVar6;
      if (piVar6 == (int *)0x0) {
        uVar3 = FUN_00803d80((int *)DAT_008c5b5c[1],DAT_008c5b5c + 5,extraout_ECX);
        *(undefined1 *)(DAT_008c5b5c + 0x15) = uVar3;
      }
      else {
        FUN_00839c00(piVar6,&param_1->x,(int *)local_18);
        uVar3 = FUN_00803d80(piVar6,local_18,extraout_ECX_00);
        *(undefined1 *)(DAT_008c5b5c + 0x15) = uVar3;
      }
    }
    if ((DAT_008c5b5c != (int *)0x0) &&
       (uVar9 = FUN_00808960(DAT_008c5b5c + 0x11,DAT_008c5b5c + 0x17,0x10), (char)uVar9 == '\0')) {
      if ((char)local_1c != '\0') {
        (**(code **)(*DAT_008c5b5c + 0x34))();
      }
      (**(code **)(*DAT_008c5b5c + 0x30))();
      piVar11 = DAT_008c5b5c + (uint)bVar12 * -2 + 0x18;
      piVar6 = DAT_008c5b5c + (uint)bVar12 * -2 + 0x12;
      DAT_008c5b5c[0x17] = DAT_008c5b5c[0x11];
      *piVar11 = *piVar6;
      piVar11[(uint)bVar12 * -2 + 1] = piVar6[(uint)bVar12 * -2 + 1];
      (piVar11 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
           (piVar6 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
    }
  }
  return;
}

