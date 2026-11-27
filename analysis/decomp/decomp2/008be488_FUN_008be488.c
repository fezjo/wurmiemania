// 008be488 FUN_008be488 size=4289

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008be488(void)

{
  double dVar1;
  double dVar2;
  uint uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  uint extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  uint extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int iVar4;
  uint extraout_EDX_08;
  uint extraout_EDX_09;
  uint extraout_EDX_10;
  uint extraout_EDX_11;
  uint extraout_EDX_12;
  uint extraout_EDX_13;
  uint extraout_EDX_14;
  uint extraout_EDX_15;
  uint extraout_EDX_16;
  uint extraout_EDX_17;
  uint extraout_EDX_18;
  int extraout_EDX_19;
  int extraout_EDX_20;
  int extraout_EDX_21;
  int extraout_EDX_22;
  int extraout_EDX_23;
  int extraout_EDX_24;
  int extraout_EDX_25;
  int extraout_EDX_26;
  int extraout_EDX_27;
  int extraout_EDX_28;
  int extraout_EDX_29;
  int extraout_EDX_30;
  int extraout_EDX_31;
  int extraout_EDX_32;
  int extraout_EDX_33;
  int extraout_EDX_34;
  int extraout_EDX_35;
  int extraout_EDX_36;
  int extraout_EDX_37;
  int extraout_EDX_38;
  bool bVar5;
  undefined1 uVar6;
  uint uVar7;
  uint uVar8;
  uint local_1c;
  int local_18;
  uint local_14;
  uint local_10;
  int local_c;
  uint local_8;
  
  _DAT_0092d124 = (double)(_DAT_008bf54c / (float)_DAT_00905368);
  local_8 = *(int *)(DAT_0092d0d8 + 4);
  local_c = 0;
  if (local_8 != 0) {
    do {
      *(undefined1 *)(local_8 + 100) = 0;
      local_8 = *(int *)(local_8 + 4);
    } while (local_8 != 0);
    local_8 = *(uint *)(DAT_0092d0d8 + 4);
    while (local_8 != 0) {
      if (*(char *)(local_8 + 100) == '\0') {
        *(undefined1 *)(local_8 + 100) = 1;
        iVar4 = *(int *)(local_8 + 0x68);
        uVar6 = SBORROW4(iVar4,1);
        uVar3 = iVar4 - 1;
        if (iVar4 == 0) {
          if ((double)CONCAT44(DAT_008c8a50,DAT_008c8a4c) - *(double *)(local_8 + 0x58) <=
              _DAT_0092d124) {
            uVar8 = 0;
            uVar7 = 4;
            uVar3 = FUN_00802b54();
            uVar3 = FUN_008057f8(uVar3,extraout_EDX,extraout_ECX,uVar7,uVar8);
            iVar4 = extraout_EDX_00;
            if ((bool)uVar6) {
              uVar3 = thunk_FUN_00802898(uVar3);
              iVar4 = extraout_EDX_01;
            }
            if ((int)uVar3 >> 0x1f != iVar4) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            *(uint *)(local_8 + 0x60) = uVar3;
            iVar4 = *(int *)(local_8 + 0x60);
            if (iVar4 == 0) {
              FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"s_bomb_1");
            }
            else if (iVar4 == 1) {
LAB_008be61c:
              FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"s_bomb_2");
            }
            else if (iVar4 == 2) {
              FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"s_bomb_3");
            }
            else if (iVar4 == 3) goto LAB_008be61c;
            local_10 = 0;
            do {
              uVar3 = local_10;
              if (0xc < local_10) {
                uVar3 = thunk_FUN_00802898(local_10);
              }
              uVar3 = (&DAT_00905370)[uVar3];
              if (*(char *)(uVar3 + 4) != '\0') {
                uVar3 = local_10;
                if (0xc < local_10) {
                  uVar3 = thunk_FUN_00802898(local_10);
                }
                dVar1 = (*(double *)((&DAT_00905370)[uVar3] + 0x20) -
                        (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                        (double)_DAT_008bf5b0;
                uVar3 = local_10;
                if (0xc < local_10) {
                  uVar3 = thunk_FUN_00802898(local_10);
                }
                dVar2 = (*(double *)((&DAT_00905370)[uVar3] + 0x28) -
                        (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                        (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4;
                if (SQRT(dVar1 * dVar1 + dVar2 * dVar2) < (double)_DAT_008bf5b8) {
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  FUN_0089e114((&DAT_00905370)[uVar3]);
                }
                local_14 = 0;
                do {
                  uVar3 = local_14;
                  if (4 < local_14) {
                    uVar3 = thunk_FUN_00802898(local_14);
                  }
                  uVar7 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(uVar3);
                    uVar7 = extraout_EDX_02;
                  }
                  if (*(char *)((&DAT_00905370)[uVar7] + 0x200 + uVar3) != '\0') {
                    uVar3 = local_14;
                    if (4 < local_14) {
                      uVar3 = thunk_FUN_00802898(local_14);
                    }
                    uVar7 = local_10;
                    if (0xc < local_10) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      uVar7 = extraout_EDX_03;
                    }
                    dVar1 = (*(double *)((&DAT_00905370)[uVar7] + 0x208 + uVar3 * 8) -
                            (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                            (double)_DAT_008bf5b0;
                    uVar3 = local_14;
                    if (4 < local_14) {
                      uVar3 = thunk_FUN_00802898(local_14);
                    }
                    uVar7 = local_10;
                    if (0xc < local_10) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      uVar7 = extraout_EDX_04;
                    }
                    iVar4 = *(int *)(*(int *)(local_8 + 0x38) + 0x44);
                    dVar2 = (*(double *)((&DAT_00905370)[uVar7] + 0x230 + uVar3 * 8) -
                            (double)*(float *)(iVar4 + 0x1c)) + (double)_DAT_008bf5b0 +
                            (double)_DAT_008bf5b4;
                    dVar1 = SQRT(dVar1 * dVar1 + dVar2 * dVar2);
                    dVar2 = (double)_DAT_008bf5b8;
                    uVar3 = CONCAT22((short)((uint)iVar4 >> 0x10),
                                     (ushort)(dVar1 < dVar2) << 8 |
                                     (ushort)(NAN(dVar1) || NAN(dVar2)) << 10 |
                                     (ushort)(dVar1 == dVar2) << 0xe);
                    if (dVar1 < dVar2) {
                      uVar3 = local_10;
                      if (0xc < local_10) {
                        uVar3 = thunk_FUN_00802898(local_10);
                      }
                      uVar3 = FUN_0089e340((&DAT_00905370)[uVar3],local_14);
                    }
                  }
                  local_14 = local_14 + 1;
                } while (local_14 != 5);
              }
              local_10 = local_10 + 1;
            } while (local_10 != 0xc);
          }
          else {
            *(undefined4 *)(local_8 + 0x68) = 1;
            *(undefined4 *)(local_8 + 0x58) = DAT_008c8a4c;
            *(undefined4 *)(local_8 + 0x5c) = DAT_008c8a50;
            uVar3 = local_8;
            if (DAT_0092d144 == '\0') {
              dVar1 = (double)CONCAT44(DAT_008c8a50,DAT_008c8a4c);
              uVar3 = CONCAT22((short)(local_8 >> 0x10),
                               (ushort)(_DAT_0092d148 < dVar1) << 8 |
                               (ushort)(NAN(_DAT_0092d148) || NAN(dVar1)) << 10 |
                               (ushort)(_DAT_0092d148 == dVar1) << 0xe);
              if (_DAT_0092d148 < dVar1) {
                DAT_0092d144 = '\x01';
              }
            }
            if (DAT_0092d144 != '\0') {
              uVar3 = FUN_008c0468((uint *)"bomb.mp3",0);
              DAT_0092d144 = '\0';
              _DAT_0092d148 =
                   (double)(_DAT_008bf564 + (float10)(double)CONCAT44(DAT_008c8a50,DAT_008c8a4c));
            }
          }
        }
        else if (uVar3 == 0) {
          if ((double)CONCAT44(DAT_008c8a50,DAT_008c8a4c) - *(double *)(local_8 + 0x58) <=
              (double)_DAT_008bf5bc) {
            uVar8 = 0;
            uVar7 = 4;
            uVar3 = FUN_00802b54();
            uVar3 = FUN_008057f8(uVar3,extraout_EDX_05,extraout_ECX_00,uVar7,uVar8);
            iVar4 = extraout_EDX_06;
            if ((bool)uVar6) {
              uVar3 = thunk_FUN_00802898(uVar3);
              iVar4 = extraout_EDX_07;
            }
            if ((int)uVar3 >> 0x1f != iVar4) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            *(uint *)(local_8 + 0x60) = uVar3;
            iVar4 = *(int *)(local_8 + 0x60);
            if (iVar4 == 0) {
              FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"x_bomb_1");
            }
            else if (iVar4 == 1) {
              FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"x_bomb_2");
            }
            else if (iVar4 == 2) {
              FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"x_bomb_3");
            }
            else if (iVar4 == 3) {
              FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"x_bomb_4");
            }
            local_10 = 0;
            do {
              uVar3 = local_10;
              if (0xc < local_10) {
                uVar3 = thunk_FUN_00802898(local_10);
              }
              if (*(char *)((&DAT_00905370)[uVar3] + 4) != '\0') {
                uVar3 = local_10;
                if (0xc < local_10) {
                  uVar3 = thunk_FUN_00802898(local_10);
                }
                dVar1 = (*(double *)((&DAT_00905370)[uVar3] + 0x20) -
                        (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                        (double)_DAT_008bf5b0;
                uVar3 = local_10;
                if (0xc < local_10) {
                  uVar3 = thunk_FUN_00802898(local_10);
                }
                dVar2 = (*(double *)((&DAT_00905370)[uVar3] + 0x28) -
                        (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                        (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4;
                if (SQRT(dVar1 * dVar1 + dVar2 * dVar2) < (double)_DAT_008bf5b8) {
LAB_008beb63:
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  FUN_0089e114((&DAT_00905370)[uVar3]);
                }
                else {
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar1 = ((*(double *)((&DAT_00905370)[uVar3] + 0x20) -
                           (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                          (double)_DAT_008bf5b0) - (double)_DAT_008bf5b0;
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar2 = (*(double *)((&DAT_00905370)[uVar3] + 0x28) -
                          (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                          (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4;
                  if (SQRT(dVar1 * dVar1 + dVar2 * dVar2) < (double)_DAT_008bf5b8)
                  goto LAB_008beb63;
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar1 = (*(double *)((&DAT_00905370)[uVar3] + 0x20) -
                          (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                          (double)_DAT_008bf5b0 + (double)_DAT_008bf5b0;
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar2 = (*(double *)((&DAT_00905370)[uVar3] + 0x28) -
                          (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                          (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4;
                  if (SQRT(dVar1 * dVar1 + dVar2 * dVar2) < (double)_DAT_008bf5b8)
                  goto LAB_008beb63;
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar1 = (*(double *)((&DAT_00905370)[uVar3] + 0x20) -
                          (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                          (double)_DAT_008bf5b0;
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar2 = ((*(double *)((&DAT_00905370)[uVar3] + 0x28) -
                           (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                           (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4) - (double)_DAT_008bf5b0;
                  if (SQRT(dVar1 * dVar1 + dVar2 * dVar2) < (double)_DAT_008bf5b8)
                  goto LAB_008beb63;
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar1 = (*(double *)((&DAT_00905370)[uVar3] + 0x20) -
                          (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                          (double)_DAT_008bf5b0;
                  uVar3 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(local_10);
                  }
                  dVar2 = (*(double *)((&DAT_00905370)[uVar3] + 0x28) -
                          (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                          (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4 + (double)_DAT_008bf5b0;
                  if (SQRT(dVar1 * dVar1 + dVar2 * dVar2) < (double)_DAT_008bf5b8)
                  goto LAB_008beb63;
                }
                local_14 = 0;
                do {
                  uVar3 = local_14;
                  if (4 < local_14) {
                    uVar3 = thunk_FUN_00802898(local_14);
                  }
                  uVar7 = local_10;
                  if (0xc < local_10) {
                    uVar3 = thunk_FUN_00802898(uVar3);
                    uVar7 = extraout_EDX_08;
                  }
                  if (*(char *)((&DAT_00905370)[uVar7] + 0x200 + uVar3) != '\0') {
                    uVar3 = local_14;
                    if (4 < local_14) {
                      uVar3 = thunk_FUN_00802898(local_14);
                    }
                    uVar7 = local_10;
                    if (0xc < local_10) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      uVar7 = extraout_EDX_09;
                    }
                    dVar1 = (*(double *)((&DAT_00905370)[uVar7] + 0x208 + uVar3 * 8) -
                            (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                            (double)_DAT_008bf5b0;
                    uVar3 = local_14;
                    if (4 < local_14) {
                      uVar3 = thunk_FUN_00802898(local_14);
                    }
                    uVar7 = local_10;
                    if (0xc < local_10) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      uVar7 = extraout_EDX_10;
                    }
                    dVar2 = (*(double *)((&DAT_00905370)[uVar7] + 0x230 + uVar3 * 8) -
                            (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                            (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4;
                    if ((double)_DAT_008bf5b8 <= SQRT(dVar1 * dVar1 + dVar2 * dVar2)) {
                      uVar3 = local_14;
                      if (4 < local_14) {
                        uVar3 = thunk_FUN_00802898(local_14);
                      }
                      uVar7 = local_10;
                      if (0xc < local_10) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                        uVar7 = extraout_EDX_11;
                      }
                      dVar1 = (*(double *)((&DAT_00905370)[uVar7] + 0x208 + uVar3 * 8) -
                              (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18))
                              + (double)_DAT_008bf5b0 + (double)_DAT_008bf5b0;
                      uVar3 = local_14;
                      if (4 < local_14) {
                        uVar3 = thunk_FUN_00802898(local_14);
                      }
                      uVar7 = local_10;
                      if (0xc < local_10) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                        uVar7 = extraout_EDX_12;
                      }
                      dVar2 = (*(double *)((&DAT_00905370)[uVar7] + 0x230 + uVar3 * 8) -
                              (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c))
                              + (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4;
                      if ((double)_DAT_008bf5b8 <= SQRT(dVar1 * dVar1 + dVar2 * dVar2)) {
                        uVar3 = local_14;
                        if (4 < local_14) {
                          uVar3 = thunk_FUN_00802898(local_14);
                        }
                        uVar7 = local_10;
                        if (0xc < local_10) {
                          uVar3 = thunk_FUN_00802898(uVar3);
                          uVar7 = extraout_EDX_13;
                        }
                        dVar1 = ((*(double *)((&DAT_00905370)[uVar7] + 0x208 + uVar3 * 8) -
                                 (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18
                                                   )) + (double)_DAT_008bf5b0) -
                                (double)_DAT_008bf5b0;
                        uVar3 = local_14;
                        if (4 < local_14) {
                          uVar3 = thunk_FUN_00802898(local_14);
                        }
                        uVar7 = local_10;
                        if (0xc < local_10) {
                          uVar3 = thunk_FUN_00802898(uVar3);
                          uVar7 = extraout_EDX_14;
                        }
                        dVar2 = (*(double *)((&DAT_00905370)[uVar7] + 0x230 + uVar3 * 8) -
                                (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)
                                ) + (double)_DAT_008bf5b0 + (double)_DAT_008bf5b4;
                        if ((double)_DAT_008bf5b8 <= SQRT(dVar1 * dVar1 + dVar2 * dVar2)) {
                          uVar3 = local_14;
                          if (4 < local_14) {
                            uVar3 = thunk_FUN_00802898(local_14);
                          }
                          uVar7 = local_10;
                          if (0xc < local_10) {
                            uVar3 = thunk_FUN_00802898(uVar3);
                            uVar7 = extraout_EDX_15;
                          }
                          dVar1 = (*(double *)((&DAT_00905370)[uVar7] + 0x208 + uVar3 * 8) -
                                  (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) +
                                                    0x18)) + (double)_DAT_008bf5b0;
                          uVar3 = local_14;
                          if (4 < local_14) {
                            uVar3 = thunk_FUN_00802898(local_14);
                          }
                          uVar7 = local_10;
                          if (0xc < local_10) {
                            uVar3 = thunk_FUN_00802898(uVar3);
                            uVar7 = extraout_EDX_16;
                          }
                          dVar2 = (*(double *)((&DAT_00905370)[uVar7] + 0x230 + uVar3 * 8) -
                                  (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) +
                                                    0x1c)) + (double)_DAT_008bf5b0 +
                                  (double)_DAT_008bf5b4 + (double)_DAT_008bf5b0;
                          if ((double)_DAT_008bf5b8 <= SQRT(dVar1 * dVar1 + dVar2 * dVar2)) {
                            uVar3 = local_14;
                            if (4 < local_14) {
                              uVar3 = thunk_FUN_00802898(local_14);
                            }
                            uVar7 = local_10;
                            if (0xc < local_10) {
                              uVar3 = thunk_FUN_00802898(uVar3);
                              uVar7 = extraout_EDX_17;
                            }
                            dVar1 = (*(double *)((&DAT_00905370)[uVar7] + 0x208 + uVar3 * 8) -
                                    (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) +
                                                      0x18)) + (double)_DAT_008bf5b0;
                            uVar3 = local_14;
                            if (4 < local_14) {
                              uVar3 = thunk_FUN_00802898(local_14);
                            }
                            uVar7 = local_10;
                            if (0xc < local_10) {
                              uVar3 = thunk_FUN_00802898(uVar3);
                              uVar7 = extraout_EDX_18;
                            }
                            dVar2 = ((*(double *)((&DAT_00905370)[uVar7] + 0x230 + uVar3 * 8) -
                                     (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) +
                                                       0x1c)) + (double)_DAT_008bf5b0 +
                                    (double)_DAT_008bf5b4) - (double)_DAT_008bf5b0;
                            if ((double)_DAT_008bf5b8 <= SQRT(dVar1 * dVar1 + dVar2 * dVar2))
                            goto LAB_008beed8;
                          }
                        }
                      }
                    }
                    uVar3 = local_10;
                    if (0xc < local_10) {
                      uVar3 = thunk_FUN_00802898(local_10);
                    }
                    FUN_0089e340((&DAT_00905370)[uVar3],local_14);
                  }
LAB_008beed8:
                  local_14 = local_14 + 1;
                } while (local_14 != 5);
              }
              local_10 = local_10 + 1;
            } while (local_10 != 0xc);
            local_10 = FUN_00802b54();
            if ((int)local_10 >> 0x1f != extraout_EDX_19) {
              local_10 = thunk_FUN_00802898(local_10);
            }
            uVar3 = FUN_00802b54();
            if ((int)uVar3 >> 0x1f != extraout_EDX_20) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            if ((int)local_10 <= (int)uVar3) {
              local_18 = (uVar3 - local_10) + 1;
              do {
                local_14 = FUN_00802b54();
                if ((int)local_14 >> 0x1f != extraout_EDX_21) {
                  local_14 = thunk_FUN_00802898(local_14);
                }
                uVar3 = FUN_00802b54();
                if ((int)uVar3 >> 0x1f != extraout_EDX_22) {
                  uVar3 = thunk_FUN_00802898(uVar3);
                }
                if ((int)local_14 <= (int)uVar3) {
                  local_1c = (uVar3 - local_14) + 1;
                  do {
                    if ((((-1 < (int)local_10) && ((int)local_10 < 0x260)) && (-1 < (int)local_14))
                       && ((int)local_14 < 0x198)) {
                      uVar3 = (uint)((longlong)(int)local_14 * 0x260);
                      if ((longlong)(int)uVar3 != (longlong)(int)local_14 * 0x260) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                      }
                      uVar7 = uVar3 + local_10;
                      if (SCARRY4(uVar3,local_10)) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      if (0x3c8ff < uVar7) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      (&DAT_008c8a54)[uVar7] = 0xff;
                    }
                    local_14 = local_14 + 1;
                    local_1c = local_1c + -1;
                  } while (local_1c != 0);
                }
                local_10 = local_10 + 1;
                local_18 = local_18 + -1;
              } while (local_18 != 0);
            }
            local_10 = FUN_00802b54();
            if ((int)local_10 >> 0x1f != extraout_EDX_23) {
              local_10 = thunk_FUN_00802898(local_10);
            }
            uVar3 = FUN_00802b54();
            if ((int)uVar3 >> 0x1f != extraout_EDX_24) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            if ((int)local_10 <= (int)uVar3) {
              local_18 = (uVar3 - local_10) + 1;
              do {
                local_14 = FUN_00802b54();
                if ((int)local_14 >> 0x1f != extraout_EDX_25) {
                  local_14 = thunk_FUN_00802898(local_14);
                }
                uVar3 = FUN_00802b54();
                if ((int)uVar3 >> 0x1f != extraout_EDX_26) {
                  uVar3 = thunk_FUN_00802898(uVar3);
                }
                if ((int)local_14 <= (int)uVar3) {
                  local_1c = (uVar3 - local_14) + 1;
                  do {
                    if (((-1 < (int)local_10) && ((int)local_10 < 0x260)) &&
                       ((-1 < (int)local_14 && ((int)local_14 < 0x198)))) {
                      uVar3 = (uint)((longlong)(int)local_14 * 0x260);
                      if ((longlong)(int)uVar3 != (longlong)(int)local_14 * 0x260) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                      }
                      uVar7 = uVar3 + local_10;
                      if (SCARRY4(uVar3,local_10)) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      if (0x3c8ff < uVar7) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      (&DAT_008c8a54)[uVar7] = 0xff;
                    }
                    local_14 = local_14 + 1;
                    local_1c = local_1c + -1;
                  } while (local_1c != 0);
                }
                local_10 = local_10 + 1;
                local_18 = local_18 + -1;
              } while (local_18 != 0);
            }
            local_10 = FUN_00802b54();
            if ((int)local_10 >> 0x1f != extraout_EDX_27) {
              local_10 = thunk_FUN_00802898(local_10);
            }
            uVar3 = FUN_00802b54();
            if ((int)uVar3 >> 0x1f != extraout_EDX_28) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            if ((int)local_10 <= (int)uVar3) {
              local_18 = (uVar3 - local_10) + 1;
              do {
                local_14 = FUN_00802b54();
                if ((int)local_14 >> 0x1f != extraout_EDX_29) {
                  local_14 = thunk_FUN_00802898(local_14);
                }
                uVar3 = FUN_00802b54();
                if ((int)uVar3 >> 0x1f != extraout_EDX_30) {
                  uVar3 = thunk_FUN_00802898(uVar3);
                }
                if ((int)local_14 <= (int)uVar3) {
                  local_1c = (uVar3 - local_14) + 1;
                  do {
                    if (((-1 < (int)local_10) && ((int)local_10 < 0x260)) &&
                       ((-1 < (int)local_14 && ((int)local_14 < 0x198)))) {
                      uVar3 = (uint)((longlong)(int)local_14 * 0x260);
                      if ((longlong)(int)uVar3 != (longlong)(int)local_14 * 0x260) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                      }
                      uVar7 = uVar3 + local_10;
                      if (SCARRY4(uVar3,local_10)) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      if (0x3c8ff < uVar7) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      (&DAT_008c8a54)[uVar7] = 0xff;
                    }
                    local_14 = local_14 + 1;
                    local_1c = local_1c + -1;
                  } while (local_1c != 0);
                }
                local_10 = local_10 + 1;
                local_18 = local_18 + -1;
              } while (local_18 != 0);
            }
            local_10 = FUN_00802b54();
            if ((int)local_10 >> 0x1f != extraout_EDX_31) {
              local_10 = thunk_FUN_00802898(local_10);
            }
            uVar3 = FUN_00802b54();
            if ((int)uVar3 >> 0x1f != extraout_EDX_32) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            if ((int)local_10 <= (int)uVar3) {
              local_18 = (uVar3 - local_10) + 1;
              do {
                local_14 = FUN_00802b54();
                if ((int)local_14 >> 0x1f != extraout_EDX_33) {
                  local_14 = thunk_FUN_00802898(local_14);
                }
                uVar3 = FUN_00802b54();
                if ((int)uVar3 >> 0x1f != extraout_EDX_34) {
                  uVar3 = thunk_FUN_00802898(uVar3);
                }
                if ((int)local_14 <= (int)uVar3) {
                  local_1c = (uVar3 - local_14) + 1;
                  do {
                    if ((((-1 < (int)local_10) && ((int)local_10 < 0x260)) && (-1 < (int)local_14))
                       && ((int)local_14 < 0x198)) {
                      uVar3 = (uint)((longlong)(int)local_14 * 0x260);
                      if ((longlong)(int)uVar3 != (longlong)(int)local_14 * 0x260) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                      }
                      uVar7 = uVar3 + local_10;
                      if (SCARRY4(uVar3,local_10)) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      if (0x3c8ff < uVar7) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      (&DAT_008c8a54)[uVar7] = 0xff;
                    }
                    local_14 = local_14 + 1;
                    local_1c = local_1c + -1;
                  } while (local_1c != 0);
                }
                local_10 = local_10 + 1;
                local_18 = local_18 + -1;
              } while (local_18 != 0);
            }
            local_10 = FUN_00802b54();
            if ((int)local_10 >> 0x1f != extraout_EDX_35) {
              local_10 = thunk_FUN_00802898(local_10);
            }
            uVar7 = FUN_00802b54();
            if ((int)uVar7 >> 0x1f != extraout_EDX_36) {
              uVar7 = thunk_FUN_00802898(uVar7);
            }
            uVar3 = uVar7 - local_10;
            if ((int)local_10 <= (int)uVar7) {
              local_18 = uVar3 + 1;
              do {
                local_14 = FUN_00802b54();
                if ((int)local_14 >> 0x1f != extraout_EDX_37) {
                  local_14 = thunk_FUN_00802898(local_14);
                }
                uVar7 = FUN_00802b54();
                if ((int)uVar7 >> 0x1f != extraout_EDX_38) {
                  uVar7 = thunk_FUN_00802898(uVar7);
                }
                uVar3 = uVar7 - local_14;
                if ((int)local_14 <= (int)uVar7) {
                  uVar3 = uVar3 + 1;
                  local_1c = uVar3;
                  do {
                    if (((-1 < (int)local_10) && ((int)local_10 < 0x260)) &&
                       ((-1 < (int)local_14 && ((int)local_14 < 0x198)))) {
                      uVar7 = (uint)((longlong)(int)local_14 * 0x260);
                      if ((longlong)(int)uVar7 != (longlong)(int)local_14 * 0x260) {
                        uVar7 = thunk_FUN_00802898(uVar7);
                      }
                      uVar3 = uVar7 + local_10;
                      if (SCARRY4(uVar7,local_10)) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                      }
                      if (0x3c8ff < uVar3) {
                        uVar3 = thunk_FUN_00802898(uVar3);
                      }
                      (&DAT_008c8a54)[uVar3] = 0xff;
                    }
                    local_14 = local_14 + 1;
                    local_1c = local_1c - 1;
                  } while (local_1c != 0);
                }
                local_10 = local_10 + 1;
                local_18 = local_18 + -1;
              } while (local_18 != 0);
            }
          }
          else {
            FUN_00894bb8(DAT_0092d0d8,local_c);
            local_c = 0;
            uVar3 = *(uint *)(DAT_0092d0d8 + 4);
            local_8 = uVar3;
          }
        }
        if (local_8 != 0) {
          bVar5 = SCARRY4(local_c,1);
          local_c = local_c + 1;
          if (bVar5) {
            thunk_FUN_00802898(uVar3);
          }
          local_8 = *(uint *)(local_8 + 4);
        }
      }
      else {
        bVar5 = SCARRY4(local_c,1);
        local_c = local_c + 1;
        if (bVar5) {
          thunk_FUN_00802898(local_8);
        }
        local_8 = *(uint *)(local_8 + 4);
      }
    }
  }
  return;
}

