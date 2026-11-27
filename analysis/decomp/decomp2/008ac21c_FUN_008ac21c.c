// 008ac21c FUN_008ac21c size=2541

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_008ac21c(uint param_1,undefined4 param_2,undefined4 param_3,double param_4)

{
  char cVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  uint uVar5;
  uint uVar6;
  undefined2 uVar9;
  int iVar7;
  uint uVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int iVar10;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int extraout_EDX_10;
  int extraout_EDX_11;
  int extraout_EDX_12;
  int extraout_EDX_13;
  int extraout_EDX_14;
  int extraout_EDX_15;
  int extraout_EDX_16;
  int extraout_EDX_17;
  int extraout_EDX_18;
  uint extraout_EDX_19;
  uint extraout_EDX_20;
  uint extraout_EDX_21;
  bool bVar11;
  float10 fVar12;
  float10 fVar13;
  int local_58;
  uint local_50;
  uint local_4c;
  uint local_48;
  double local_44;
  byte local_35;
  undefined8 local_2c;
  double local_24;
  double local_1c;
  double local_14;
  undefined1 local_9;
  
  local_9 = 0;
  _DAT_0092d104 = 0.0;
  DAT_0092d114 = 0;
  uVar5 = param_1;
  if (0xc < param_1) {
    uVar5 = thunk_FUN_00802898(param_1);
  }
  local_14 = *(double *)((&DAT_00905370)[uVar5] + 0x30);
  uVar5 = param_1;
  if (0xc < param_1) {
    uVar5 = thunk_FUN_00802898(param_1);
  }
  local_1c = *(double *)((&DAT_00905370)[uVar5] + 0x38);
  uVar5 = param_1;
  if (0xc < param_1) {
    uVar5 = thunk_FUN_00802898(param_1);
  }
  local_24 = *(double *)((&DAT_00905370)[uVar5] + 0x40);
  local_2c = (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
  dVar2 = local_2c + param_4;
  do {
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar5 = thunk_FUN_00802898(param_1);
    }
    local_35 = *(byte *)((&DAT_00905370)[uVar5] + 0x11e1);
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar5 = thunk_FUN_00802898(param_1);
    }
    local_44 = *(double *)((&DAT_00905370)[uVar5] + 0x11e8);
    fVar12 = (float10)local_44;
    uVar5 = (uint)local_35;
    if (0xf < uVar5) {
      uVar5 = thunk_FUN_00802898(uVar5);
    }
    uVar6 = (uint)((longlong)(int)uVar5 * 2);
    if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
      uVar6 = thunk_FUN_00802898(uVar6);
    }
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar6 = thunk_FUN_00802898(uVar6);
      uVar5 = extraout_EDX;
    }
    if (fVar12 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0x10e8 + uVar6 * 8) <
        (float10)local_2c) {
      do {
        fVar12 = (float10)local_44;
        uVar5 = (uint)local_35;
        if (0xf < uVar5) {
          uVar5 = thunk_FUN_00802898(uVar5);
        }
        uVar6 = (uint)((longlong)(int)uVar5 * 2);
        if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
          uVar6 = thunk_FUN_00802898(uVar6);
        }
        uVar5 = param_1;
        if (0xc < param_1) {
          uVar6 = thunk_FUN_00802898(uVar6);
          uVar5 = extraout_EDX_00;
        }
        local_44 = (double)(fVar12 + (float10)*(double *)
                                               ((&DAT_00905370)[uVar5] + 0x10e8 + uVar6 * 8));
        bVar11 = local_35 == 0xff;
        local_35 = local_35 + 1;
        if (bVar11) {
          thunk_FUN_00802898(uVar6);
        }
        fVar12 = (float10)local_44;
        uVar5 = (uint)local_35;
        if (0xf < uVar5) {
          uVar5 = thunk_FUN_00802898(uVar5);
        }
        uVar6 = (uint)((longlong)(int)uVar5 * 2);
        if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
          uVar6 = thunk_FUN_00802898(uVar6);
        }
        uVar5 = param_1;
        if (0xc < param_1) {
          uVar6 = thunk_FUN_00802898(uVar6);
          uVar5 = extraout_EDX_01;
        }
        if ((float10)local_2c <
            fVar12 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0x10e8 + uVar6 * 8)) break;
        uVar5 = param_1;
        if (0xc < param_1) {
          uVar5 = thunk_FUN_00802898(param_1);
        }
      } while (local_35 < *(byte *)((&DAT_00905370)[uVar5] + 0x11e0));
    }
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar5 = thunk_FUN_00802898(param_1);
    }
    if (*(byte *)((&DAT_00905370)[uVar5] + 0x11e0) <= local_35) {
      iVar7 = CONCAT22((short)((uint)(&DAT_00905370)[uVar5] >> 0x10),
                       (ushort)(local_2c < dVar2) << 8 | (ushort)(NAN(local_2c) || NAN(dVar2)) << 10
                       | (ushort)(local_2c == dVar2) << 0xe);
      if (local_2c < dVar2 != 0) {
        local_9 = 0;
      }
LAB_008acc00:
      return CONCAT31((int3)((uint)iVar7 >> 8),local_9);
    }
    uVar5 = (uint)local_35;
    if (0xf < uVar5) {
      uVar5 = thunk_FUN_00802898(uVar5);
    }
    uVar6 = (uint)((longlong)(int)uVar5 * 2);
    if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
      uVar6 = thunk_FUN_00802898(uVar6);
    }
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar6 = thunk_FUN_00802898(uVar6);
      uVar5 = extraout_EDX_02;
    }
    cVar1 = *(char *)((&DAT_00905370)[uVar5] + 0x10e0 + uVar6 * 8);
    if (cVar1 == '\x01') {
      local_24 = local_24 - (double)_DAT_008acc0c;
    }
    else if (cVar1 == '\x02') {
      local_24 = local_24 + (double)_DAT_008acc0c;
    }
    if (local_24 < (double)_DAT_008acc10) {
      local_24 = local_24 + (double)_DAT_008acc14;
    }
    if ((double)_DAT_008acc14 < local_24) {
      local_24 = local_24 - (double)_DAT_008acc14;
    }
    fVar13 = (_DAT_008acc18 * (float10)local_24) / (float10)_DAT_008acc24;
    FUN_00802b1c();
    uVar5 = param_1;
    fVar12 = _DAT_008acc28;
    if (0xc < param_1) {
      uVar5 = thunk_FUN_00802898(param_1);
    }
    local_14 = (double)(fVar12 * (float10)*(double *)((&DAT_00905370)[uVar5] + 0x60) * fVar13 +
                       (float10)local_14);
    fVar13 = (_DAT_008acc18 * (float10)local_24) / (float10)_DAT_008acc24;
    FUN_00802b44();
    uVar5 = param_1;
    fVar12 = _DAT_008acc28;
    if (0xc < param_1) {
      uVar5 = thunk_FUN_00802898(param_1);
    }
    local_1c = (double)(fVar12 * (float10)*(double *)((&DAT_00905370)[uVar5] + 0x60) * fVar13 +
                       (float10)local_1c);
    dVar3 = (double)_DAT_008acc34;
    uVar9 = (undefined2)((uint)(&DAT_00905370)[uVar5] >> 0x10);
    iVar7 = CONCAT22(uVar9,(ushort)(local_14 < dVar3) << 8 |
                           (ushort)(NAN(local_14) || NAN(dVar3)) << 10 |
                           (ushort)(local_14 == dVar3) << 0xe);
    if (local_14 < dVar3 != 0) goto LAB_008acc00;
    dVar3 = (double)_DAT_008acc38;
    iVar7 = CONCAT22(uVar9,(ushort)(local_14 < dVar3) << 8 |
                           (ushort)(NAN(local_14) || NAN(dVar3)) << 10 |
                           (ushort)(local_14 == dVar3) << 0xe);
    if (local_14 < dVar3 == 0 && (local_14 == dVar3) == 0) goto LAB_008acc00;
    dVar3 = (double)_DAT_008acc34;
    iVar7 = CONCAT22(uVar9,(ushort)(local_1c < dVar3) << 8 |
                           (ushort)(NAN(local_1c) || NAN(dVar3)) << 10 |
                           (ushort)(local_1c == dVar3) << 0xe);
    if (local_1c < dVar3 != 0) goto LAB_008acc00;
    dVar3 = (double)_DAT_008acc3c;
    iVar7 = CONCAT22(uVar9,(ushort)(local_1c < dVar3) << 8 |
                           (ushort)(NAN(local_1c) || NAN(dVar3)) << 10 |
                           (ushort)(local_1c == dVar3) << 0xe);
    if (local_1c < dVar3 == 0 && (local_1c == dVar3) == 0) goto LAB_008acc00;
    uVar5 = FUN_00802b54();
    iVar7 = FUN_00802b54();
    bVar11 = false;
    uVar6 = FUN_00805758(0x260,0,extraout_ECX,iVar7);
    iVar7 = extraout_EDX_04;
    if (bVar11) {
      uVar6 = thunk_FUN_00802898(uVar6);
      iVar7 = extraout_EDX_05;
    }
    uVar8 = uVar6 + uVar5;
    iVar10 = iVar7 + extraout_EDX_03 + (uint)CARRY4(uVar6,uVar5);
    if (SCARRY4(iVar7,extraout_EDX_03) != SCARRY4(iVar7 + extraout_EDX_03,(uint)CARRY4(uVar6,uVar5))
       ) {
      uVar8 = thunk_FUN_00802898(uVar8);
      iVar10 = extraout_EDX_06;
    }
    if (iVar10 != 0 || 0x3c8ff < uVar8) {
      uVar8 = thunk_FUN_00802898(uVar8);
    }
    if ((&DAT_008c8a54)[uVar8] == -1) {
      uVar5 = FUN_00802b54();
      iVar7 = FUN_00802b54();
      bVar11 = false;
      uVar6 = FUN_00805758(0x260,0,extraout_ECX_00,iVar7);
      iVar7 = extraout_EDX_08;
      if (bVar11) {
        uVar6 = thunk_FUN_00802898(uVar6);
        iVar7 = extraout_EDX_09;
      }
      uVar8 = uVar6 + uVar5;
      iVar10 = iVar7 + extraout_EDX_07 + (uint)CARRY4(uVar6,uVar5);
      if (SCARRY4(iVar7,extraout_EDX_07) !=
          SCARRY4(iVar7 + extraout_EDX_07,(uint)CARRY4(uVar6,uVar5))) {
        uVar8 = thunk_FUN_00802898(uVar8);
        iVar10 = extraout_EDX_10;
      }
      if (iVar10 != 0 || 0x3c8ff < uVar8) {
        uVar8 = thunk_FUN_00802898(uVar8);
      }
      if ((&DAT_008c8a54)[uVar8] != -1) goto LAB_008ac6d3;
      uVar5 = FUN_00802b54();
      iVar7 = FUN_00802b54();
      bVar11 = false;
      uVar6 = FUN_00805758(0x260,0,extraout_ECX_01,iVar7);
      iVar7 = extraout_EDX_12;
      if (bVar11) {
        uVar6 = thunk_FUN_00802898(uVar6);
        iVar7 = extraout_EDX_13;
      }
      uVar8 = uVar6 + uVar5;
      iVar10 = iVar7 + extraout_EDX_11 + (uint)CARRY4(uVar6,uVar5);
      if (SCARRY4(iVar7,extraout_EDX_11) !=
          SCARRY4(iVar7 + extraout_EDX_11,(uint)CARRY4(uVar6,uVar5))) {
        uVar8 = thunk_FUN_00802898(uVar8);
        iVar10 = extraout_EDX_14;
      }
      if (iVar10 != 0 || 0x3c8ff < uVar8) {
        uVar8 = thunk_FUN_00802898(uVar8);
      }
      if ((&DAT_008c8a54)[uVar8] != -1) goto LAB_008ac6d3;
      uVar5 = FUN_00802b54();
      iVar7 = FUN_00802b54();
      bVar11 = false;
      uVar6 = FUN_00805758(0x260,0,extraout_ECX_02,iVar7);
      iVar7 = extraout_EDX_16;
      if (bVar11) {
        uVar6 = thunk_FUN_00802898(uVar6);
        iVar7 = extraout_EDX_17;
      }
      uVar8 = uVar6 + uVar5;
      iVar10 = iVar7 + extraout_EDX_15 + (uint)CARRY4(uVar6,uVar5);
      if (SCARRY4(iVar7,extraout_EDX_15) !=
          SCARRY4(iVar7 + extraout_EDX_15,(uint)CARRY4(uVar6,uVar5))) {
        uVar8 = thunk_FUN_00802898(uVar8);
        iVar10 = extraout_EDX_18;
      }
      if (iVar10 != 0 || 0x3c8ff < uVar8) {
        uVar8 = thunk_FUN_00802898(uVar8);
      }
      if ((&DAT_008c8a54)[uVar8] != -1) goto LAB_008ac6d3;
    }
    else {
LAB_008ac6d3:
      fVar12 = (float10)local_2c - (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
      iVar7 = CONCAT22((short)(uVar8 >> 0x10),
                       (ushort)(_DAT_008acc40 < fVar12) << 8 |
                       (ushort)(NAN(_DAT_008acc40) || NAN(fVar12)) << 10 |
                       (ushort)(_DAT_008acc40 == fVar12) << 0xe);
      if (_DAT_008acc40 < fVar12 != 0) goto LAB_008acc00;
    }
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar5 = thunk_FUN_00802898(param_1);
    }
    if (*(char *)((&DAT_00905370)[uVar5] + 0x1250) == '\0') {
      local_50 = 0;
      do {
        uVar5 = local_50;
        if (0xc < local_50) {
          uVar5 = thunk_FUN_00802898(local_50);
        }
        if ((*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') && (local_50 != param_1)) {
          local_4c = 0;
          do {
            uVar5 = local_4c;
            if (0x40 < local_4c) {
              uVar5 = thunk_FUN_00802898(local_4c);
            }
            uVar6 = local_50;
            if (0xc < local_50) {
              uVar5 = thunk_FUN_00802898(uVar5);
              uVar6 = extraout_EDX_19;
            }
            if (*(char *)((&DAT_00905370)[uVar6] + 0x7e8 + uVar5) != '\0') {
              fVar12 = (float10)local_14;
              uVar5 = local_4c;
              if (0x40 < local_4c) {
                uVar5 = thunk_FUN_00802898(local_4c);
              }
              uVar6 = local_50;
              if (0xc < local_50) {
                uVar5 = thunk_FUN_00802898(uVar5);
                uVar6 = extraout_EDX_20;
              }
              fVar12 = fVar12 - (float10)*(double *)((&DAT_00905370)[uVar6] + 0x3d8 + uVar5 * 8);
              fVar13 = (float10)local_1c;
              uVar5 = local_4c;
              if (0x40 < local_4c) {
                uVar5 = thunk_FUN_00802898(local_4c);
              }
              uVar6 = local_50;
              if (0xc < local_50) {
                uVar5 = thunk_FUN_00802898(uVar5);
                uVar6 = extraout_EDX_21;
              }
              fVar13 = fVar13 - (float10)*(double *)((&DAT_00905370)[uVar6] + 0x5e0 + uVar5 * 8);
              fVar13 = SQRT(fVar12 * fVar12 + fVar13 * fVar13);
              fVar12 = (float10)_DAT_008acc4c;
              iVar7 = CONCAT22((short)(uVar5 >> 0x10),
                               (ushort)(fVar13 < fVar12) << 8 |
                               (ushort)(NAN(fVar13) || NAN(fVar12)) << 10 |
                               (ushort)(fVar13 == fVar12) << 0xe);
              if (fVar13 < fVar12 != 0) goto LAB_008acc00;
            }
            local_4c = local_4c + 1;
          } while (local_4c != 0x41);
        }
        local_50 = local_50 + 1;
      } while (local_50 != 0xc);
    }
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar5 = thunk_FUN_00802898(param_1);
    }
    if (*(char *)((&DAT_00905370)[uVar5] + 0x1251) == '\0') {
      local_50 = 0;
      do {
        uVar5 = local_50;
        if (0xc < local_50) {
          uVar5 = thunk_FUN_00802898(local_50);
        }
        if ((*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') && (local_50 != param_1)) {
          uVar5 = local_50;
          if (0xc < local_50) {
            uVar5 = thunk_FUN_00802898(local_50);
          }
          if (*(char *)((&DAT_00905370)[uVar5] + 0xefd) != '\0') {
            fVar12 = (float10)local_14;
            uVar5 = local_50;
            if (0xc < local_50) {
              uVar5 = thunk_FUN_00802898(local_50);
            }
            fVar12 = fVar12 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0xee0);
            fVar13 = (float10)local_1c;
            uVar5 = local_50;
            if (0xc < local_50) {
              uVar5 = thunk_FUN_00802898(local_50);
            }
            fVar13 = fVar13 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0xee8);
            fVar13 = SQRT(fVar12 * fVar12 + fVar13 * fVar13);
            fVar12 = (float10)_DAT_008acc50;
            iVar7 = CONCAT22((short)((uint)(&DAT_00905370)[uVar5] >> 0x10),
                             (ushort)(fVar13 < fVar12) << 8 |
                             (ushort)(NAN(fVar13) || NAN(fVar12)) << 10 |
                             (ushort)(fVar13 == fVar12) << 0xe);
            if (fVar13 < fVar12 != 0) goto LAB_008acc00;
          }
        }
        local_50 = local_50 + 1;
      } while (local_50 != 0xc);
    }
    for (iVar10 = *(int *)(DAT_0092d0dc + 4); iVar10 != 0; iVar10 = *(int *)(iVar10 + 4)) {
      if (*(uint *)(iVar10 + 0x50) != param_1) {
        dVar3 = (local_14 - (double)*(float *)(*(int *)(*(int *)(iVar10 + 0x38) + 0x44) + 0x18)) +
                (double)_DAT_008acc0c;
        iVar7 = *(int *)(*(int *)(iVar10 + 0x38) + 0x44);
        dVar4 = (local_1c - (double)*(float *)(iVar7 + 0x1c)) + (double)_DAT_008acc0c +
                (double)_DAT_008acc50;
        dVar3 = SQRT(dVar3 * dVar3 + dVar4 * dVar4);
        dVar4 = (double)_DAT_008acc54;
        iVar7 = CONCAT22((short)((uint)iVar7 >> 0x10),
                         (ushort)(dVar3 < dVar4) << 8 | (ushort)(NAN(dVar3) || NAN(dVar4)) << 10 |
                         (ushort)(dVar3 == dVar4) << 0xe);
        if (dVar3 < dVar4 != 0) goto LAB_008acc00;
      }
    }
    for (iVar10 = *(int *)(DAT_0092d0d8 + 4); iVar10 != 0; iVar10 = *(int *)(iVar10 + 4)) {
      dVar3 = (local_14 - (double)*(float *)(*(int *)(*(int *)(iVar10 + 0x38) + 0x44) + 0x18)) +
              (double)_DAT_008acc0c;
      iVar7 = *(int *)(*(int *)(iVar10 + 0x38) + 0x44);
      dVar4 = (local_1c - (double)*(float *)(iVar7 + 0x1c)) + (double)_DAT_008acc0c +
              (double)_DAT_008acc50;
      dVar3 = SQRT(dVar3 * dVar3 + dVar4 * dVar4);
      dVar4 = (double)_DAT_008acc58;
      iVar7 = CONCAT22((short)((uint)iVar7 >> 0x10),
                       (ushort)(dVar3 < dVar4) << 8 | (ushort)(NAN(dVar3) || NAN(dVar4)) << 10 |
                       (ushort)(dVar3 == dVar4) << 0xe);
      if (dVar3 < dVar4 != 0) goto LAB_008acc00;
    }
    for (iVar10 = *(int *)(DAT_0092d0d4 + 4); iVar10 != 0; iVar10 = *(int *)(iVar10 + 4)) {
      if (*(uint *)(iVar10 + 0x50) != param_1) {
        dVar3 = (local_14 - (double)*(float *)(*(int *)(*(int *)(iVar10 + 0x38) + 0x44) + 0x18)) +
                (double)_DAT_008acc0c;
        iVar7 = *(int *)(*(int *)(iVar10 + 0x38) + 0x44);
        dVar4 = (local_1c - (double)*(float *)(iVar7 + 0x1c)) + (double)_DAT_008acc0c +
                (double)_DAT_008acc50;
        dVar3 = SQRT(dVar3 * dVar3 + dVar4 * dVar4);
        dVar4 = (double)_DAT_008acc54;
        iVar7 = CONCAT22((short)((uint)iVar7 >> 0x10),
                         (ushort)(dVar3 < dVar4) << 8 | (ushort)(NAN(dVar3) || NAN(dVar4)) << 10 |
                         (ushort)(dVar3 == dVar4) << 0xe);
        if (dVar3 < dVar4 != 0) goto LAB_008acc00;
      }
    }
    local_4c = 0;
    do {
      uVar5 = local_4c;
      if (0xc < local_4c) {
        uVar5 = thunk_FUN_00802898(local_4c);
      }
      iVar7 = (&DAT_00905370)[uVar5];
      if (*(char *)(iVar7 + 4) != '\0') {
        uVar5 = local_4c;
        if (0xc < local_4c) {
          uVar5 = thunk_FUN_00802898(local_4c);
        }
        iVar7 = (&DAT_00905370)[uVar5];
        if (*(char *)(iVar7 + 0xf20) != '\0') {
          fVar12 = (float10)local_14;
          uVar5 = local_4c;
          if (0xc < local_4c) {
            uVar5 = thunk_FUN_00802898(local_4c);
          }
          fVar12 = fVar12 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0xee0);
          fVar13 = (float10)local_1c;
          uVar5 = local_4c;
          if (0xc < local_4c) {
            uVar5 = thunk_FUN_00802898(local_4c);
          }
          fVar13 = fVar13 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0xee8);
          fVar13 = SQRT(fVar12 * fVar12 + fVar13 * fVar13);
          fVar12 = (float10)_DAT_008acc5c;
          iVar7 = CONCAT22((short)((uint)(&DAT_00905370)[uVar5] >> 0x10),
                           (ushort)(fVar13 < fVar12) << 8 |
                           (ushort)(NAN(fVar13) || NAN(fVar12)) << 10 |
                           (ushort)(fVar13 == fVar12) << 0xe);
          if (fVar13 < fVar12 != 0) goto LAB_008acc00;
        }
      }
      local_4c = local_4c + 1;
    } while (local_4c != 0xc);
    local_2c = (double)(_DAT_008acc28 + (float10)local_2c);
    _DAT_0092d104 = (double)(_DAT_008acc28 + (float10)_DAT_0092d104);
    if (local_2c >= dVar2) {
      local_9 = 1;
    }
    uVar5 = (uint)CONCAT21((short)((uint)iVar7 >> 0x10),local_2c < dVar2) << 8;
    if ((DAT_0090855c != '\0') && (uVar5 = DAT_0092d100, -1 < (int)DAT_0092d100)) {
      local_58 = DAT_0092d100 + 1;
      local_48 = 0;
      do {
        uVar5 = local_48;
        if (0xb < local_48) {
          uVar5 = thunk_FUN_00802898(local_48);
        }
        if (2 < (byte)(&DAT_00908e48)[uVar5]) {
          uVar5 = local_48;
          if (0xb < local_48) {
            uVar5 = thunk_FUN_00802898(local_48);
          }
          if ((byte)(&DAT_00908e48)[uVar5] < 10) {
            uVar5 = local_48;
            if (0xb < local_48) {
              uVar5 = thunk_FUN_00802898(local_48);
            }
            if ((&DAT_00908e54)[uVar5] != '\x04') {
              uVar5 = local_48;
              if (0xb < local_48) {
                uVar5 = thunk_FUN_00802898(local_48);
              }
              if ((&DAT_00908e54)[uVar5] != '\x05') {
                uVar5 = local_48;
                if (0xb < local_48) {
                  uVar5 = thunk_FUN_00802898(local_48);
                }
                if ((&DAT_00908e54)[uVar5] != '\x06') {
                  uVar5 = local_48;
                  if (0xb < local_48) {
                    uVar5 = thunk_FUN_00802898(local_48);
                  }
                  iVar7 = *(int *)(&DAT_00908ec0 + uVar5 * 4);
                  uVar6 = local_48;
                  if (0xb < local_48) {
                    uVar6 = thunk_FUN_00802898(local_48);
                  }
                  uVar5 = uVar6 & 0xffff0000;
                  if (SQRT(((double)iVar7 - local_14) * ((double)iVar7 - local_14) +
                           ((double)*(int *)(&DAT_00908ef0 + uVar6 * 4) - local_1c) *
                           ((double)*(int *)(&DAT_00908ef0 + uVar6 * 4) - local_1c)) <=
                      (double)_DAT_008acc60) {
                    DAT_0092d114 = 1;
                  }
                }
              }
            }
          }
        }
        local_48 = local_48 + 1;
        local_58 = local_58 + -1;
      } while (local_58 != 0);
    }
    dVar3 = dVar2 + (double)_DAT_008acc4c;
    iVar7 = CONCAT22((short)(uVar5 >> 0x10),
                     (ushort)(dVar3 < local_2c) << 8 | (ushort)(NAN(dVar3) || NAN(local_2c)) << 10 |
                     (ushort)(dVar3 == local_2c) << 0xe);
    if (dVar3 < local_2c != 0 || (dVar3 == local_2c) != 0) goto LAB_008acc00;
  } while( true );
}

