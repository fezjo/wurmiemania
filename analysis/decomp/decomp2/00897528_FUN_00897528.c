// 00897528 FUN_00897528 size=1654

void FUN_00897528(uint param_1)

{
  double *pdVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  uint uVar14;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int iVar15;
  int extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  uint uVar16;
  uint extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int extraout_EDX_10;
  int extraout_EDX_11;
  uint extraout_EDX_12;
  uint extraout_EDX_13;
  uint extraout_EDX_14;
  int extraout_EDX_15;
  int extraout_EDX_16;
  int extraout_EDX_17;
  int iVar17;
  int extraout_EDX_18;
  uint extraout_EDX_19;
  uint extraout_EDX_20;
  uint extraout_EDX_21;
  int extraout_EDX_22;
  int extraout_EDX_23;
  int extraout_EDX_24;
  int extraout_EDX_25;
  uint extraout_EDX_26;
  uint extraout_EDX_27;
  uint extraout_EDX_28;
  bool bVar18;
  int local_58;
  uint local_54;
  
  uVar11 = param_1;
  if (0xc < param_1) {
    uVar11 = thunk_FUN_00802898(param_1);
  }
  pdVar1 = (double *)((&DAT_00905370)[uVar11] + 0x30);
  dVar9 = *pdVar1;
  dVar6 = *pdVar1;
  dVar3 = *pdVar1;
  uVar11 = param_1;
  if (0xc < param_1) {
    uVar11 = thunk_FUN_00802898(param_1);
  }
  pdVar1 = (double *)((&DAT_00905370)[uVar11] + 8);
  dVar8 = *pdVar1;
  dVar5 = *pdVar1;
  dVar2 = *pdVar1;
  uVar11 = param_1;
  if (0xc < param_1) {
    uVar11 = thunk_FUN_00802898(param_1);
  }
  pdVar1 = (double *)((&DAT_00905370)[uVar11] + 0x38);
  dVar10 = *pdVar1;
  dVar7 = *pdVar1;
  dVar4 = *pdVar1;
  uVar11 = param_1;
  if (0xc < param_1) {
    uVar11 = thunk_FUN_00802898(param_1);
  }
  pdVar1 = (double *)((&DAT_00905370)[uVar11] + 0x10);
  if ((dVar2 != dVar3) || (dVar4 != *pdVar1)) {
    if (ABS(dVar5 - dVar6) <= ABS(*pdVar1 - dVar7)) {
      if (*pdVar1 <= dVar10) {
        local_54 = FUN_00802b54();
        if ((int)local_54 >> 0x1f != extraout_EDX_22) {
          local_54 = thunk_FUN_00802898(local_54);
        }
        uVar11 = FUN_00802b54();
        if ((int)uVar11 >> 0x1f != extraout_EDX_23) {
          uVar11 = thunk_FUN_00802898(uVar11);
        }
        if ((int)local_54 <= (int)uVar11) {
          local_58 = (uVar11 - local_54) + 1;
          do {
            uVar11 = FUN_00802b54();
            uVar13 = (uint)((longlong)(int)local_54 * 0x260);
            if ((longlong)(int)uVar13 != (longlong)(int)local_54 * 0x260) {
              uVar13 = thunk_FUN_00802898(uVar13);
            }
            uVar14 = uVar13 + uVar11;
            iVar12 = ((int)uVar13 >> 0x1f) + extraout_EDX_24;
            iVar17 = iVar12 + (uint)CARRY4(uVar13,uVar11);
            if (SCARRY4((int)uVar13 >> 0x1f,extraout_EDX_24) !=
                SCARRY4(iVar12,(uint)CARRY4(uVar13,uVar11))) {
              uVar14 = thunk_FUN_00802898(uVar14);
              iVar17 = extraout_EDX_25;
            }
            if ((int)uVar14 >> 0x1f != iVar17) {
              uVar14 = thunk_FUN_00802898(uVar14);
            }
            uVar11 = uVar14;
            if ((-1 < (int)uVar14) && ((int)uVar14 < 0x3c901)) {
              uVar11 = param_1;
              if (0xff < param_1) {
                uVar11 = thunk_FUN_00802898(param_1);
              }
              uVar13 = uVar14;
              if (0x3c8ff < uVar14) {
                uVar11 = thunk_FUN_00802898(uVar11);
                uVar13 = extraout_EDX_26;
              }
              (&DAT_008c8a54)[uVar13] = (char)uVar11;
            }
            uVar13 = uVar14 - 1;
            if (SBORROW4(uVar14,1)) {
              uVar11 = thunk_FUN_00802898(uVar11);
            }
            if ((-1 < (int)uVar13) && ((int)uVar13 < 0x3c901)) {
              uVar11 = param_1;
              if (0xff < param_1) {
                uVar11 = thunk_FUN_00802898(param_1);
              }
              uVar16 = uVar13;
              if (0x3c8ff < uVar13) {
                uVar11 = thunk_FUN_00802898(uVar11);
                uVar16 = extraout_EDX_27;
              }
              (&DAT_008c8a54)[uVar16] = (char)uVar11;
            }
            uVar14 = uVar14 - 0x261;
            if (SBORROW4(uVar13,0x260)) {
              thunk_FUN_00802898(uVar11);
            }
            if ((-1 < (int)uVar14) && ((int)uVar14 < 0x3c901)) {
              uVar11 = param_1;
              if (0xff < param_1) {
                uVar11 = thunk_FUN_00802898(param_1);
              }
              if (0x3c8ff < uVar14) {
                uVar11 = thunk_FUN_00802898(uVar11);
                uVar14 = extraout_EDX_28;
              }
              (&DAT_008c8a54)[uVar14] = (char)uVar11;
            }
            local_54 = local_54 + 1;
            local_58 = local_58 + -1;
          } while (local_58 != 0);
        }
      }
      else {
        local_54 = FUN_00802b54();
        if ((int)local_54 >> 0x1f != extraout_EDX_15) {
          local_54 = thunk_FUN_00802898(local_54);
        }
        uVar11 = FUN_00802b54();
        if ((int)uVar11 >> 0x1f != extraout_EDX_16) {
          uVar11 = thunk_FUN_00802898(uVar11);
        }
        if ((int)local_54 <= (int)uVar11) {
          local_58 = (uVar11 - local_54) + 1;
          do {
            uVar11 = FUN_00802b54();
            uVar13 = (uint)((longlong)(int)local_54 * 0x260);
            if ((longlong)(int)uVar13 != (longlong)(int)local_54 * 0x260) {
              uVar13 = thunk_FUN_00802898(uVar13);
            }
            uVar14 = uVar13 + uVar11;
            iVar12 = ((int)uVar13 >> 0x1f) + extraout_EDX_17;
            iVar17 = iVar12 + (uint)CARRY4(uVar13,uVar11);
            if (SCARRY4((int)uVar13 >> 0x1f,extraout_EDX_17) !=
                SCARRY4(iVar12,(uint)CARRY4(uVar13,uVar11))) {
              uVar14 = thunk_FUN_00802898(uVar14);
              iVar17 = extraout_EDX_18;
            }
            if ((int)uVar14 >> 0x1f != iVar17) {
              uVar14 = thunk_FUN_00802898(uVar14);
            }
            uVar11 = uVar14;
            if ((-1 < (int)uVar14) && ((int)uVar14 < 0x3c901)) {
              uVar11 = param_1;
              if (0xff < param_1) {
                uVar11 = thunk_FUN_00802898(param_1);
              }
              uVar13 = uVar14;
              if (0x3c8ff < uVar14) {
                uVar11 = thunk_FUN_00802898(uVar11);
                uVar13 = extraout_EDX_19;
              }
              (&DAT_008c8a54)[uVar13] = (char)uVar11;
            }
            uVar13 = uVar14 - 1;
            if (SBORROW4(uVar14,1)) {
              uVar11 = thunk_FUN_00802898(uVar11);
            }
            if ((-1 < (int)uVar13) && ((int)uVar13 < 0x3c901)) {
              uVar11 = param_1;
              if (0xff < param_1) {
                uVar11 = thunk_FUN_00802898(param_1);
              }
              uVar16 = uVar13;
              if (0x3c8ff < uVar13) {
                uVar11 = thunk_FUN_00802898(uVar11);
                uVar16 = extraout_EDX_20;
              }
              (&DAT_008c8a54)[uVar16] = (char)uVar11;
            }
            uVar14 = uVar14 - 0x261;
            if (SBORROW4(uVar13,0x260)) {
              thunk_FUN_00802898(uVar11);
            }
            if ((-1 < (int)uVar14) && ((int)uVar14 < 0x3c901)) {
              uVar11 = param_1;
              if (0xff < param_1) {
                uVar11 = thunk_FUN_00802898(param_1);
              }
              if (0x3c8ff < uVar14) {
                uVar11 = thunk_FUN_00802898(uVar11);
                uVar14 = extraout_EDX_21;
              }
              (&DAT_008c8a54)[uVar14] = (char)uVar11;
            }
            local_54 = local_54 + 1;
            local_58 = local_58 + -1;
          } while (local_58 != 0);
        }
      }
    }
    else if (dVar8 <= dVar9) {
      local_54 = FUN_00802b54();
      if ((int)local_54 >> 0x1f != extraout_EDX_07) {
        local_54 = thunk_FUN_00802898(local_54);
      }
      uVar11 = FUN_00802b54();
      if ((int)uVar11 >> 0x1f != extraout_EDX_08) {
        uVar11 = thunk_FUN_00802898(uVar11);
      }
      if ((int)local_54 <= (int)uVar11) {
        local_58 = (uVar11 - local_54) + 1;
        do {
          iVar12 = FUN_00802b54();
          bVar18 = false;
          uVar11 = FUN_00805758(0x260,0,extraout_ECX_00,iVar12);
          iVar12 = extraout_EDX_09;
          if (bVar18) {
            uVar11 = thunk_FUN_00802898(uVar11);
            iVar12 = extraout_EDX_10;
          }
          uVar13 = local_54 + uVar11;
          iVar17 = ((int)local_54 >> 0x1f) + iVar12;
          iVar15 = iVar17 + (uint)CARRY4(local_54,uVar11);
          if (SCARRY4((int)local_54 >> 0x1f,iVar12) != SCARRY4(iVar17,(uint)CARRY4(local_54,uVar11))
             ) {
            uVar13 = thunk_FUN_00802898(uVar13);
            iVar15 = extraout_EDX_11;
          }
          if ((int)uVar13 >> 0x1f != iVar15) {
            uVar13 = thunk_FUN_00802898(uVar13);
          }
          uVar11 = uVar13;
          if ((-1 < (int)uVar13) && ((int)uVar13 < 0x3c901)) {
            uVar11 = param_1;
            if (0xff < param_1) {
              uVar11 = thunk_FUN_00802898(param_1);
            }
            uVar14 = uVar13;
            if (0x3c8ff < uVar13) {
              uVar11 = thunk_FUN_00802898(uVar11);
              uVar14 = extraout_EDX_12;
            }
            (&DAT_008c8a54)[uVar14] = (char)uVar11;
          }
          uVar14 = uVar13 - 1;
          if (SBORROW4(uVar13,1)) {
            uVar11 = thunk_FUN_00802898(uVar11);
          }
          if ((-1 < (int)uVar14) && ((int)uVar14 < 0x3c901)) {
            uVar11 = param_1;
            if (0xff < param_1) {
              uVar11 = thunk_FUN_00802898(param_1);
            }
            uVar16 = uVar14;
            if (0x3c8ff < uVar14) {
              uVar11 = thunk_FUN_00802898(uVar11);
              uVar16 = extraout_EDX_13;
            }
            (&DAT_008c8a54)[uVar16] = (char)uVar11;
          }
          uVar13 = uVar13 - 0x261;
          if (SBORROW4(uVar14,0x260)) {
            thunk_FUN_00802898(uVar11);
          }
          if ((-1 < (int)uVar13) && ((int)uVar13 < 0x3c901)) {
            uVar11 = param_1;
            if (0xff < param_1) {
              uVar11 = thunk_FUN_00802898(param_1);
            }
            if (0x3c8ff < uVar13) {
              uVar11 = thunk_FUN_00802898(uVar11);
              uVar13 = extraout_EDX_14;
            }
            (&DAT_008c8a54)[uVar13] = (char)uVar11;
          }
          local_54 = local_54 + 1;
          local_58 = local_58 + -1;
        } while (local_58 != 0);
      }
    }
    else {
      local_54 = FUN_00802b54();
      if ((int)local_54 >> 0x1f != extraout_EDX) {
        local_54 = thunk_FUN_00802898(local_54);
      }
      uVar11 = FUN_00802b54();
      if ((int)uVar11 >> 0x1f != extraout_EDX_00) {
        uVar11 = thunk_FUN_00802898(uVar11);
      }
      if ((int)local_54 <= (int)uVar11) {
        local_58 = (uVar11 - local_54) + 1;
        do {
          iVar12 = FUN_00802b54();
          bVar18 = false;
          uVar11 = FUN_00805758(0x260,0,extraout_ECX,iVar12);
          iVar12 = extraout_EDX_01;
          if (bVar18) {
            uVar11 = thunk_FUN_00802898(uVar11);
            iVar12 = extraout_EDX_02;
          }
          uVar13 = local_54 + uVar11;
          iVar17 = ((int)local_54 >> 0x1f) + iVar12;
          iVar15 = iVar17 + (uint)CARRY4(local_54,uVar11);
          if (SCARRY4((int)local_54 >> 0x1f,iVar12) != SCARRY4(iVar17,(uint)CARRY4(local_54,uVar11))
             ) {
            uVar13 = thunk_FUN_00802898(uVar13);
            iVar15 = extraout_EDX_03;
          }
          if ((int)uVar13 >> 0x1f != iVar15) {
            uVar13 = thunk_FUN_00802898(uVar13);
          }
          uVar11 = uVar13;
          if ((-1 < (int)uVar13) && ((int)uVar13 < 0x3c901)) {
            uVar11 = param_1;
            if (0xff < param_1) {
              uVar11 = thunk_FUN_00802898(param_1);
            }
            uVar14 = uVar13;
            if (0x3c8ff < uVar13) {
              uVar11 = thunk_FUN_00802898(uVar11);
              uVar14 = extraout_EDX_04;
            }
            (&DAT_008c8a54)[uVar14] = (char)uVar11;
          }
          uVar14 = uVar13 - 1;
          if (SBORROW4(uVar13,1)) {
            uVar11 = thunk_FUN_00802898(uVar11);
          }
          if ((-1 < (int)uVar14) && ((int)uVar14 < 0x3c901)) {
            uVar11 = param_1;
            if (0xff < param_1) {
              uVar11 = thunk_FUN_00802898(param_1);
            }
            uVar16 = uVar14;
            if (0x3c8ff < uVar14) {
              uVar11 = thunk_FUN_00802898(uVar11);
              uVar16 = extraout_EDX_05;
            }
            (&DAT_008c8a54)[uVar16] = (char)uVar11;
          }
          uVar13 = uVar13 - 0x261;
          if (SBORROW4(uVar14,0x260)) {
            thunk_FUN_00802898(uVar11);
          }
          if ((-1 < (int)uVar13) && ((int)uVar13 < 0x3c901)) {
            uVar11 = param_1;
            if (0xff < param_1) {
              uVar11 = thunk_FUN_00802898(param_1);
            }
            if (0x3c8ff < uVar13) {
              uVar11 = thunk_FUN_00802898(uVar11);
              uVar13 = extraout_EDX_06;
            }
            (&DAT_008c8a54)[uVar13] = (char)uVar11;
          }
          local_54 = local_54 + 1;
          local_58 = local_58 + -1;
        } while (local_58 != 0);
      }
    }
  }
  return;
}

