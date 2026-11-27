// 008acf24 FUN_008acf24 size=8890

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008acf24(uint param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  double dVar2;
  double dVar3;
  char cVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  int iVar8;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  undefined4 extraout_ECX_17;
  undefined4 extraout_ECX_18;
  undefined4 extraout_ECX_19;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  undefined4 extraout_ECX_22;
  undefined4 extraout_ECX_23;
  undefined4 extraout_ECX_24;
  undefined4 extraout_ECX_25;
  undefined4 extraout_ECX_26;
  int iVar9;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 extraout_EDX_02;
  uint extraout_EDX_03;
  undefined4 extraout_EDX_04;
  uint extraout_EDX_05;
  uint extraout_EDX_06;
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
  int extraout_EDX_19;
  uint extraout_EDX_20;
  int extraout_EDX_21;
  uint extraout_EDX_22;
  int extraout_EDX_23;
  undefined4 extraout_EDX_24;
  undefined4 extraout_EDX_25;
  undefined4 extraout_EDX_26;
  undefined4 extraout_EDX_27;
  int extraout_EDX_28;
  int extraout_EDX_29;
  int extraout_EDX_30;
  int extraout_EDX_31;
  int extraout_EDX_32;
  int extraout_EDX_33;
  uint extraout_EDX_34;
  int extraout_EDX_35;
  uint extraout_EDX_36;
  int extraout_EDX_37;
  uint extraout_EDX_38;
  int extraout_EDX_39;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  bool bVar13;
  float10 fVar14;
  float10 fVar15;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int local_74 [25];
  undefined1 local_d;
  uint local_c;
  uint local_8;
  
  bVar12 = 0;
  puStack_90 = (undefined1 *)(local_74 + 0x1c);
  iVar9 = 0;
  local_74[0] = 0;
  puStack_94 = &LAB_008af232;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  piVar1 = local_74 + 0x1c;
  local_8 = param_1;
  if (0xb < param_1) {
    param_1 = thunk_FUN_00802898(param_1);
    param_3 = extraout_ECX;
    iVar9 = extraout_EDX;
    piVar1 = (int *)puStack_90;
  }
  puStack_90 = (undefined1 *)piVar1;
  uVar5 = (uint)((longlong)(int)param_1 * 3);
  if ((longlong)(int)uVar5 != (longlong)(int)param_1 * 3) {
    uVar5 = thunk_FUN_00802898(uVar5);
    param_3 = extraout_ECX_00;
    iVar9 = extraout_EDX_00;
  }
  if ((&DAT_009084cc)[uVar5 * 4] == '\x03') {
    uVar5 = local_8;
    if (0xc < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
    }
    fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0xf48);
    uVar5 = local_8;
    if (0xc < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
    }
    if (fVar14 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0xf50) <
        (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf68) == '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 1;
        local_c = FUN_0080317c(2);
        if (local_c == 0) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 1;
        }
        else {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf41) = 1;
        }
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        iVar9 = (&DAT_00905370)[uVar5];
        *(undefined4 *)(iVar9 + 0xf48) = DAT_008c8a4c;
        *(undefined4 *)(iVar9 + 0xf4c) = DAT_008c8a50;
        uVar5 = FUN_00802b54();
        iVar9 = FUN_0080317c(uVar5);
        fVar14 = (float10)_DAT_008af250 / (float10)_DAT_00905368 +
                 (float10)iVar9 / (float10)_DAT_008af244;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(double *)((&DAT_00905370)[uVar5] + 0xf50) = (double)fVar14;
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf41) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        iVar9 = (&DAT_00905370)[uVar5];
        *(undefined4 *)(iVar9 + 0xf48) = DAT_008c8a4c;
        *(undefined4 *)(iVar9 + 0xf4c) = DAT_008c8a50;
        uVar5 = FUN_00802b54();
        iVar9 = FUN_0080317c(uVar5);
        fVar14 = (float10)_DAT_008af248 / (float10)_DAT_00905368 +
                 (float10)iVar9 / (float10)_DAT_008af244;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(double *)((&DAT_00905370)[uVar5] + 0xf50) = (double)fVar14;
      }
    }
    uVar5 = local_8;
    if (0xc < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
    }
    fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0xf58);
    uVar5 = local_8;
    if (0xc < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
    }
    if (fVar14 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0xf60) <
        (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf69) == '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf69) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        iVar9 = (&DAT_00905370)[uVar5];
        *(undefined4 *)(iVar9 + 0xf58) = DAT_008c8a4c;
        *(undefined4 *)(iVar9 + 0xf5c) = DAT_008c8a50;
        uVar5 = FUN_00802b54();
        iVar9 = FUN_0080317c(uVar5);
        fVar14 = (float10)_DAT_008af248 / (float10)_DAT_00905368 +
                 (float10)iVar9 / (float10)_DAT_008af244;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(double *)((&DAT_00905370)[uVar5] + 0xf60) = (double)fVar14;
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf69) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        iVar9 = (&DAT_00905370)[uVar5];
        *(undefined4 *)(iVar9 + 0xf58) = DAT_008c8a4c;
        *(undefined4 *)(iVar9 + 0xf5c) = DAT_008c8a50;
        uVar5 = FUN_00802b54();
        iVar9 = FUN_0080317c(uVar5);
        fVar14 = (float10)_DAT_008af248 / (float10)_DAT_00905368 +
                 (float10)iVar9 / (float10)_DAT_008af244;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(double *)((&DAT_00905370)[uVar5] + 0xf60) = (double)fVar14;
      }
    }
  }
  else if ((&DAT_009084cc)[uVar5 * 4] == '\x04') {
    uVar5 = local_8;
    if (0xc < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
      param_3 = extraout_ECX_01;
      iVar9 = extraout_EDX_01;
    }
    cVar4 = *(char *)((&DAT_00905370)[uVar5] + 0xfd0);
    if (cVar4 == '\0') {
      _DAT_0092d10c = 0;
      _DAT_0092d110 = 0;
      DAT_0092d115 = '\0';
      local_c = 0;
      do {
        FUN_008ab54c(local_8,local_c);
        uVar5 = FUN_008ac21c(local_8,extraout_EDX_02,extraout_ECX_02,
                             (double)(_DAT_008af258 / (float)_DAT_00905368));
        local_d = (undefined1)uVar5;
        if (DAT_0092d115 == '\0') {
          dVar2 = (double)CONCAT44(DAT_0092d108,DAT_0092d104);
          dVar3 = (double)CONCAT44(_DAT_0092d110,_DAT_0092d10c);
          uVar5 = CONCAT22((short)(uVar5 >> 0x10),
                           (ushort)(dVar2 < dVar3) << 8 | (ushort)(NAN(dVar2) || NAN(dVar3)) << 10 |
                           (ushort)(dVar2 == dVar3) << 0xe);
          if ((dVar2 >= dVar3 && (dVar2 == dVar3) == 0) || (DAT_0092d114 != '\0')) {
            _DAT_0092d10c = DAT_0092d104;
            _DAT_0092d110 = DAT_0092d108;
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            uVar5 = (&DAT_00905370)[uVar5];
            uVar7 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(uVar5);
              uVar7 = extraout_EDX_03;
            }
            puVar10 = (undefined4 *)(uVar5 + 0x10e0);
            puVar11 = (undefined4 *)((&DAT_00905370)[uVar7] + 0xfe0);
            for (iVar9 = 0x40; iVar9 != 0; iVar9 = iVar9 + -1) {
              *puVar11 = *puVar10;
              puVar10 = puVar10 + (uint)bVar12 * -2 + 1;
              puVar11 = puVar11 + (uint)bVar12 * -2 + 1;
            }
            if (DAT_0092d114 != '\0') {
              DAT_0092d115 = '\x01';
            }
          }
        }
        bVar13 = SCARRY4(local_c,1);
        local_c = local_c + 1;
        if (bVar13) {
          thunk_FUN_00802898(uVar5);
        }
      } while (local_c != 0x15);
      uVar5 = 0;
      local_c = 0;
      do {
        bVar13 = SCARRY4(local_c,1);
        local_c = local_c + 1;
        if (bVar13) {
          thunk_FUN_00802898(uVar5);
        }
        FUN_008ac030(local_8);
        uVar5 = FUN_008ac21c(local_8,extraout_EDX_04,extraout_ECX_03,
                             (double)(_DAT_008af258 / (float)_DAT_00905368));
        local_d = (undefined1)uVar5;
        if (DAT_0092d115 == '\0') {
          dVar2 = (double)CONCAT44(DAT_0092d108,DAT_0092d104);
          dVar3 = (double)CONCAT44(_DAT_0092d110,_DAT_0092d10c);
          uVar5 = CONCAT22((short)(uVar5 >> 0x10),
                           (ushort)(dVar2 < dVar3) << 8 | (ushort)(NAN(dVar2) || NAN(dVar3)) << 10 |
                           (ushort)(dVar2 == dVar3) << 0xe);
          if ((dVar2 >= dVar3 && (dVar2 == dVar3) == 0) || (DAT_0092d114 != '\0')) {
            _DAT_0092d10c = DAT_0092d104;
            _DAT_0092d110 = DAT_0092d108;
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            uVar5 = (&DAT_00905370)[uVar5];
            uVar7 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(uVar5);
              uVar7 = extraout_EDX_05;
            }
            puVar10 = (undefined4 *)(uVar5 + 0x10e0);
            puVar11 = (undefined4 *)((&DAT_00905370)[uVar7] + 0xfe0);
            for (iVar9 = 0x40; iVar9 != 0; iVar9 = iVar9 + -1) {
              *puVar11 = *puVar10;
              puVar10 = puVar10 + (uint)bVar12 * -2 + 1;
              puVar11 = puVar11 + (uint)bVar12 * -2 + 1;
            }
            if (DAT_0092d114 != '\0') {
              DAT_0092d115 = '\x01';
            }
          }
        }
      } while (local_c != 200);
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfd0) = 2;
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      uVar5 = (&DAT_00905370)[uVar5];
      uVar7 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(uVar5);
        uVar7 = extraout_EDX_06;
      }
      iVar9 = (&DAT_00905370)[uVar7];
      puVar10 = (undefined4 *)(uVar5 + 0xfe0);
      puVar11 = (undefined4 *)(iVar9 + 0x10e0);
      for (iVar8 = 0x40; iVar8 != 0; iVar8 = iVar8 + -1) {
        *puVar11 = *puVar10;
        puVar10 = puVar10 + (uint)bVar12 * -2 + 1;
        puVar11 = puVar11 + (uint)bVar12 * -2 + 1;
      }
      param_3 = 0;
    }
    else if (cVar4 == '\x02') {
      FUN_0083a0dc(*(int *)(*(int *)PTR_DAT_008c408c + 0x2fc),(uint *)"RUNNING PROGRAM");
      uVar6 = FUN_008acc64(local_8);
      if ((char)uVar6 == '\0') {
        uVar5 = local_8;
        param_3 = extraout_ECX_04;
        iVar9 = extraout_EDX_07;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX_05;
          iVar9 = extraout_EDX_08;
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfd0) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX_06;
          iVar9 = extraout_EDX_09;
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX_07;
          iVar9 = extraout_EDX_10;
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX_08;
          iVar9 = extraout_EDX_11;
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf41) = 0;
      }
      else {
        uVar6 = FUN_008ac21c(local_8,extraout_EDX_07,extraout_ECX_04,
                             (double)(_DAT_008af274 / (float)_DAT_00905368));
        param_3 = extraout_ECX_09;
        iVar9 = extraout_EDX_12;
        if ((char)uVar6 == '\0') {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
            param_3 = extraout_ECX_10;
            iVar9 = extraout_EDX_13;
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfd0) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
            param_3 = extraout_ECX_11;
            iVar9 = extraout_EDX_14;
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
            param_3 = extraout_ECX_12;
            iVar9 = extraout_EDX_15;
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
            param_3 = extraout_ECX_13;
            iVar9 = extraout_EDX_16;
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf41) = 0;
        }
      }
    }
    else if (cVar4 == '\x03') {
      fVar14 = (float10)_DAT_008af278 / (float10)_DAT_00905368;
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
        param_3 = extraout_ECX_14;
        iVar9 = extraout_EDX_17;
      }
      if (fVar14 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0xfd8) <
          (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX_15;
          iVar9 = extraout_EDX_18;
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfd0) = 0;
      }
    }
    uVar5 = local_8;
    if (0xc < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
      param_3 = extraout_ECX_16;
      iVar9 = extraout_EDX_19;
    }
    switch(*(undefined1 *)((&DAT_00905370)[uVar5] + 0x70)) {
    case 2:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf6a) == '\0') {
        local_c = 0;
        do {
          if (local_c != local_8) {
            uVar5 = local_c;
            if (0xc < local_c) {
              uVar5 = thunk_FUN_00802898(local_c);
            }
            if (*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') {
              if (DAT_0092cf94 == 0) {
LAB_008ad811:
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar14 = fVar14 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar15 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar15 = fVar15 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                if (SQRT(fVar14 * fVar14 + fVar15 * fVar15) < (float10)_DAT_008af27c) {
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  iVar9 = (&DAT_00905370)[uVar5];
                  *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
                  *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
                  fVar14 = (float10)_DAT_008af274 / (float10)_DAT_00905368 +
                           (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
                  break;
                }
              }
              else if (DAT_0092cf94 == 1) {
                uVar5 = local_c;
                if (0xb < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                uVar7 = (uint)((longlong)(int)uVar5 * 3);
                if ((longlong)(int)uVar7 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                }
                uVar7 = CONCAT31((int3)(uVar7 >> 8),(&DAT_009084d7)[uVar7 * 4]);
                uVar5 = local_8;
                if (0xb < local_8) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  uVar5 = extraout_EDX_20;
                }
                iVar9 = (int)((longlong)(int)uVar5 * 3);
                if ((longlong)iVar9 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  iVar9 = extraout_EDX_21;
                }
                if ((char)uVar7 != (&DAT_009084d7)[iVar9 * 4]) goto LAB_008ad811;
              }
            }
          }
          local_c = local_c + 1;
        } while (local_c != 0xc);
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (*(double *)((&DAT_00905370)[uVar5] + 0xf78) <
            (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 0;
        }
      }
      break;
    case 3:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf6a) == '\0') {
        local_c = 0;
        do {
          if (local_c != local_8) {
            uVar5 = local_c;
            if (0xc < local_c) {
              uVar5 = thunk_FUN_00802898(local_c);
            }
            if (*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') {
              if (DAT_0092cf94 == 0) {
LAB_008ada3d:
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                if (*(char *)((&DAT_00905370)[uVar5] + 0xf80) != '\0') {
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  iVar9 = (&DAT_00905370)[uVar5];
                  *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
                  *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
                  fVar14 = (float10)_DAT_008af278 / (float10)_DAT_00905368 +
                           (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
                  break;
                }
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar14 = fVar14 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar15 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar15 = fVar15 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                if (SQRT(fVar14 * fVar14 + fVar15 * fVar15) < (float10)_DAT_008af278) {
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  iVar9 = (&DAT_00905370)[uVar5];
                  *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
                  *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
                  fVar14 = (float10)_DAT_008af278 / (float10)_DAT_00905368 +
                           (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
                  break;
                }
              }
              else if (DAT_0092cf94 == 1) {
                uVar5 = local_c;
                if (0xb < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                uVar7 = (uint)((longlong)(int)uVar5 * 3);
                if ((longlong)(int)uVar7 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                }
                uVar7 = CONCAT31((int3)(uVar7 >> 8),(&DAT_009084d7)[uVar7 * 4]);
                uVar5 = local_8;
                if (0xb < local_8) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  uVar5 = extraout_EDX_22;
                }
                iVar9 = (int)((longlong)(int)uVar5 * 3);
                if ((longlong)iVar9 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  iVar9 = extraout_EDX_23;
                }
                if ((char)uVar7 != (&DAT_009084d7)[iVar9 * 4]) goto LAB_008ada3d;
              }
            }
          }
          local_c = local_c + 1;
        } while (local_c != 0xc);
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (*(double *)((&DAT_00905370)[uVar5] + 0xf78) <
            (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 0;
        }
      }
      break;
    case 5:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf42) == '\0') {
        cVar4 = FUN_008aada8(local_8);
        if (cVar4 == '\0') {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
        }
        else {
          uVar6 = FUN_008ab090(local_8,extraout_EDX_24,extraout_ECX_17,3.0);
          if ((char)uVar6 != '\0') {
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          }
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
      }
      break;
    case 6:
    case 0x10:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if ((*(char *)((&DAT_00905370)[uVar5] + 0xf81) == '\0') &&
         ((cVar4 = FUN_008aada8(local_8), cVar4 == '\0' ||
          (cVar4 = FUN_008ab148(local_8,extraout_EDX_25,extraout_ECX_18,10.0,48.0,1.0),
          cVar4 != '\0')))) {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfd0) = 3;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        iVar9 = (&DAT_00905370)[uVar5];
        *(undefined4 *)(iVar9 + 0xfd8) = DAT_008c8a4c;
        *(undefined4 *)(iVar9 + 0xfdc) = DAT_008c8a50;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf41) = 0;
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 0;
      }
      break;
    case 7:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if ((*(char *)((&DAT_00905370)[uVar5] + 0xf82) == '\0') &&
         ((cVar4 = FUN_008aada8(local_8), cVar4 == '\0' ||
          (cVar4 = FUN_008ab3ac(local_8), cVar4 != '\0')))) {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf82) = 1;
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf82) = 0;
      }
      break;
    case 8:
    case 0xd:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf83) == '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf83) = 1;
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf83) = 0;
      }
      break;
    case 9:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf81) == '\0') {
        cVar4 = FUN_008aada8(local_8);
        if (cVar4 == '\0') {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 1;
        }
        else {
          cVar4 = FUN_008aaf5c(local_8,extraout_EDX_26,extraout_ECX_19,28.0,18.0);
          if (cVar4 != '\0') {
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 1;
          }
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 0;
      }
      break;
    case 10:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
        param_3 = extraout_ECX_21;
        iVar9 = extraout_EDX_28;
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf84) == '\0') {
        cVar4 = FUN_008aaf5c(local_8,iVar9,param_3,40.0,1.0);
        if (cVar4 != '\0') {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf84) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined4 *)((&DAT_00905370)[uVar5] + 0xf88) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          iVar9 = (&DAT_00905370)[uVar5];
          *(undefined4 *)(iVar9 + 0xf90) = DAT_008c8a4c;
          *(undefined4 *)(iVar9 + 0xf94) = DAT_008c8a50;
          uVar5 = FUN_00802b54();
          iVar9 = FUN_0080317c(uVar5);
          fVar14 = (float10)iVar9 / (float10)_DAT_008af244;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(double *)((&DAT_00905370)[uVar5] + 0xf98) = (double)fVar14;
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0xf90);
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (fVar14 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0xf98) <
            (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          uVar5 = (&DAT_00905370)[uVar5];
          piVar1 = (int *)(uVar5 + 0xf88);
          iVar9 = *piVar1;
          *piVar1 = *piVar1 + 1;
          if (SCARRY4(iVar9,1)) {
            thunk_FUN_00802898(uVar5);
          }
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          iVar9 = (&DAT_00905370)[uVar5];
          *(undefined4 *)(iVar9 + 0xf90) = DAT_008c8a4c;
          *(undefined4 *)(iVar9 + 0xf94) = DAT_008c8a50;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          uVar5 = *(uint *)((&DAT_00905370)[uVar5] + 0xf88) & 0x80000001;
          if ((int)uVar5 < 0) {
            uVar5 = (uVar5 - 1 | 0xfffffffe) + 1;
          }
          if (uVar5 == 1) {
            uVar5 = FUN_00802b54();
            iVar9 = FUN_0080317c(uVar5);
            fVar14 = (float10)iVar9 / (float10)_DAT_008af244;
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(double *)((&DAT_00905370)[uVar5] + 0xf98) = (double)fVar14;
          }
          else {
            uVar5 = FUN_00802b54();
            iVar9 = FUN_0080317c(uVar5);
            fVar14 = (float10)iVar9 / (float10)_DAT_008af244;
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(double *)((&DAT_00905370)[uVar5] + 0xf98) = (double)fVar14;
          }
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          if (*(int *)((&DAT_00905370)[uVar5] + 0xf88) == 4) {
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf84) = 0;
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
          }
        }
      }
      break;
    case 0xb:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 4000) == '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 4000) = 1;
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 4000) = 0;
      }
      break;
    case 0xc:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
        param_3 = extraout_ECX_22;
        iVar9 = extraout_EDX_29;
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf42) == '\0') {
        cVar4 = FUN_008aaf5c(local_8,iVar9,param_3,32.0,1.0);
        if ((cVar4 != '\0') || (cVar4 = FUN_008aada8(local_8), cVar4 == '\0')) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          iVar9 = (&DAT_00905370)[uVar5];
          *(undefined4 *)(iVar9 + 0xfa8) = DAT_008c8a4c;
          *(undefined4 *)(iVar9 + 0xfac) = DAT_008c8a50;
          fVar14 = (float10)_DAT_008af288 / (float10)_DAT_00905368;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(double *)((&DAT_00905370)[uVar5] + 0xfb0) = (double)fVar14;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfa1) = 1;
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
      }
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xfa1) != '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0xfa8);
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (fVar14 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0xfb0) <
            (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfa1) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        }
      }
      break;
    case 0xe:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
        param_3 = extraout_ECX_23;
        iVar9 = extraout_EDX_30;
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf42) == '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX_24;
          iVar9 = extraout_EDX_31;
        }
        if ((*(char *)((&DAT_00905370)[uVar5] + 0xfb8) == '\0') &&
           ((cVar4 = FUN_008aaf5c(local_8,iVar9,param_3,20.0,1.0), cVar4 != '\0' ||
            (cVar4 = FUN_008aada8(local_8), cVar4 == '\0')))) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          iVar9 = (&DAT_00905370)[uVar5];
          *(undefined4 *)(iVar9 + 0xfc0) = DAT_008c8a4c;
          *(undefined4 *)(iVar9 + 0xfc4) = DAT_008c8a50;
          fVar14 = (float10)_DAT_008af28c / (float10)_DAT_00905368;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(double *)((&DAT_00905370)[uVar5] + 0xfc8) = (double)fVar14;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfb8) = 1;
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
      }
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xfb8) != '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0xfc0);
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (fVar14 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0xfc8) <
            (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfb8) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        }
      }
      break;
    case 0xf:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
        param_3 = extraout_ECX_25;
        iVar9 = extraout_EDX_32;
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf42) == '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX_26;
          iVar9 = extraout_EDX_33;
        }
        if ((*(char *)((&DAT_00905370)[uVar5] + 0xfb8) == '\0') &&
           ((cVar4 = FUN_008aaf5c(local_8,iVar9,param_3,10.0,1.0), cVar4 != '\0' ||
            (cVar4 = FUN_008aada8(local_8), cVar4 == '\0')))) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          iVar9 = (&DAT_00905370)[uVar5];
          *(undefined4 *)(iVar9 + 0xfc0) = DAT_008c8a4c;
          *(undefined4 *)(iVar9 + 0xfc4) = DAT_008c8a50;
          fVar14 = (float10)_DAT_008af28c / (float10)_DAT_00905368;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(double *)((&DAT_00905370)[uVar5] + 0xfc8) = (double)fVar14;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfb8) = 1;
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
      }
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xfb8) != '\0') {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0xfc0);
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (fVar14 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0xfc8) <
            (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xfb8) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        }
      }
      break;
    case 0x11:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf6a) == '\0') {
        local_c = 0;
        do {
          if (local_c != local_8) {
            uVar5 = local_c;
            if (0xc < local_c) {
              uVar5 = thunk_FUN_00802898(local_c);
            }
            if (*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') {
              if (DAT_0092cf94 == 0) {
LAB_008aeadc:
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar14 = fVar14 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar15 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar15 = fVar15 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                if (SQRT(fVar14 * fVar14 + fVar15 * fVar15) < (float10)_DAT_008af27c) {
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  iVar9 = (&DAT_00905370)[uVar5];
                  *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
                  *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
                  fVar14 = (float10)_DAT_008af290 / (float10)_DAT_00905368 +
                           (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
                  break;
                }
              }
              else if (DAT_0092cf94 == 1) {
                uVar5 = local_c;
                if (0xb < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                uVar7 = (uint)((longlong)(int)uVar5 * 3);
                if ((longlong)(int)uVar7 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                }
                uVar7 = CONCAT31((int3)(uVar7 >> 8),(&DAT_009084d7)[uVar7 * 4]);
                uVar5 = local_8;
                if (0xb < local_8) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  uVar5 = extraout_EDX_34;
                }
                iVar9 = (int)((longlong)(int)uVar5 * 3);
                if ((longlong)iVar9 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  iVar9 = extraout_EDX_35;
                }
                if ((char)uVar7 != (&DAT_009084d7)[iVar9 * 4]) goto LAB_008aeadc;
              }
            }
          }
          local_c = local_c + 1;
        } while (local_c != 0xc);
        cVar4 = FUN_008aada8(local_8);
        if (cVar4 == '\0') {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          iVar9 = (&DAT_00905370)[uVar5];
          *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
          *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
          fVar14 = (float10)_DAT_008af248 / (float10)_DAT_00905368 +
                   (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (*(double *)((&DAT_00905370)[uVar5] + 0xf78) <
            (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 0;
        }
      }
      break;
    case 0x12:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf6a) == '\0') {
        local_c = 0;
        do {
          if (local_c != local_8) {
            uVar5 = local_c;
            if (0xc < local_c) {
              uVar5 = thunk_FUN_00802898(local_c);
            }
            if (*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') {
              if (DAT_0092cf94 == 0) {
LAB_008aedb2:
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar14 = fVar14 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar15 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar15 = fVar15 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                if (SQRT(fVar14 * fVar14 + fVar15 * fVar15) < (float10)_DAT_008af27c) {
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  iVar9 = (&DAT_00905370)[uVar5];
                  *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
                  *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
                  fVar14 = (float10)_DAT_008af28c / (float10)_DAT_00905368 +
                           (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
                  break;
                }
              }
              else if (DAT_0092cf94 == 1) {
                uVar5 = local_c;
                if (0xb < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                uVar7 = (uint)((longlong)(int)uVar5 * 3);
                if ((longlong)(int)uVar7 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                }
                uVar7 = CONCAT31((int3)(uVar7 >> 8),(&DAT_009084d7)[uVar7 * 4]);
                uVar5 = local_8;
                if (0xb < local_8) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  uVar5 = extraout_EDX_36;
                }
                iVar9 = (int)((longlong)(int)uVar5 * 3);
                if ((longlong)iVar9 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  iVar9 = extraout_EDX_37;
                }
                if ((char)uVar7 != (&DAT_009084d7)[iVar9 * 4]) goto LAB_008aedb2;
              }
            }
          }
          local_c = local_c + 1;
        } while (local_c != 0xc);
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (*(double *)((&DAT_00905370)[uVar5] + 0xf78) <
            (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 0;
        }
      }
      break;
    case 0x13:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf6a) == '\0') {
        local_c = 0;
        do {
          if (local_c != local_8) {
            uVar5 = local_c;
            if (0xc < local_c) {
              uVar5 = thunk_FUN_00802898(local_c);
            }
            if (*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') {
              if (DAT_0092cf94 == 0) {
LAB_008aefde:
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar14 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar14 = fVar14 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
                uVar5 = local_8;
                if (0xc < local_8) {
                  uVar5 = thunk_FUN_00802898(local_8);
                }
                fVar15 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                uVar5 = local_c;
                if (0xc < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                fVar15 = fVar15 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
                if (SQRT(fVar14 * fVar14 + fVar15 * fVar15) < (float10)_DAT_008af27c) {
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  iVar9 = (&DAT_00905370)[uVar5];
                  *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
                  *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
                  iVar9 = FUN_0080317c(0x1e);
                  fVar14 = (((float10)iVar9 / (float10)_DAT_008af294 + (float10)_DAT_008af298) *
                           (float10)_DAT_008af28c) / (float10)_DAT_00905368 +
                           (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
                  uVar5 = local_8;
                  if (0xc < local_8) {
                    uVar5 = thunk_FUN_00802898(local_8);
                  }
                  *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
                  break;
                }
              }
              else if (DAT_0092cf94 == 1) {
                uVar5 = local_c;
                if (0xb < local_c) {
                  uVar5 = thunk_FUN_00802898(local_c);
                }
                uVar7 = (uint)((longlong)(int)uVar5 * 3);
                if ((longlong)(int)uVar7 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                }
                uVar7 = CONCAT31((int3)(uVar7 >> 8),(&DAT_009084d7)[uVar7 * 4]);
                uVar5 = local_8;
                if (0xb < local_8) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  uVar5 = extraout_EDX_38;
                }
                iVar9 = (int)((longlong)(int)uVar5 * 3);
                if ((longlong)iVar9 != (longlong)(int)uVar5 * 3) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                  iVar9 = extraout_EDX_39;
                }
                if ((char)uVar7 != (&DAT_009084d7)[iVar9 * 4]) goto LAB_008aefde;
              }
            }
          }
          local_c = local_c + 1;
        } while (local_c != 0xc);
        cVar4 = FUN_008aada8(local_8);
        if (cVar4 == '\0') {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          iVar9 = (&DAT_00905370)[uVar5];
          *(undefined4 *)(iVar9 + 0xf70) = DAT_008c8a4c;
          *(undefined4 *)(iVar9 + 0xf74) = DAT_008c8a50;
          fVar14 = (float10)_DAT_008af29c / (float10)_DAT_00905368 +
                   (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(double *)((&DAT_00905370)[uVar5] + 0xf78) = (double)fVar14;
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        if (*(double *)((&DAT_00905370)[uVar5] + 0xf78) <
            (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c)) {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf6a) = 0;
        }
      }
      break;
    case 0x14:
      uVar5 = local_8;
      if (0xc < local_8) {
        uVar5 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 0xf81) == '\0') {
        cVar4 = FUN_008aada8(local_8);
        if (cVar4 == '\0') {
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
          uVar5 = local_8;
          if (0xc < local_8) {
            uVar5 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 1;
        }
        else {
          cVar4 = FUN_008aaf5c(local_8,extraout_EDX_27,extraout_ECX_20,36.0,28.0);
          if (cVar4 != '\0') {
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 1;
            uVar5 = local_8;
            if (0xc < local_8) {
              uVar5 = thunk_FUN_00802898(local_8);
            }
            *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 1;
          }
        }
      }
      else {
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf42) = 0;
        uVar5 = local_8;
        if (0xc < local_8) {
          uVar5 = thunk_FUN_00802898(local_8);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf81) = 0;
      }
    }
  }
  *in_FS_OFFSET = uStack_98;
  puStack_90 = &LAB_008af239;
  puStack_94 = (undefined1 *)0x8af231;
  FUN_00804934(local_74);
  return;
}

