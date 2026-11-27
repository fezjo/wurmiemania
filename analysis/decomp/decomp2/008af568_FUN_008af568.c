// 008af568 FUN_008af568 size=2588

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008af568(int param_1)

{
  bool bVar1;
  char cVar2;
  undefined3 extraout_var;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  uint extraout_EDX_07;
  int iVar6;
  int extraout_EDX_08;
  uint extraout_EDX_09;
  uint extraout_EDX_10;
  uint extraout_EDX_11;
  uint extraout_EDX_12;
  int extraout_EDX_13;
  uint extraout_EDX_14;
  uint local_10;
  uint local_c;
  
  local_c = 0;
  do {
    bVar1 = FUN_0085dd8c(*(int *)(*(int *)(DAT_008c87b4 + 0x308) + 0x44),local_c);
    uVar3 = CONCAT31(extraout_var,bVar1);
    uVar4 = local_c;
    if (0xff < local_c) {
      uVar3 = thunk_FUN_00802898(uVar3);
      uVar4 = extraout_EDX;
    }
    (&DAT_009053a4)[uVar4] = (char)uVar3;
    local_c = local_c + 1;
  } while (local_c != 0x100);
  FUN_0085f754(*(int *)(param_1 + 0x308));
  uVar5 = extraout_ECX;
  if (DAT_0092d37c != '\0') {
    local_c = 0;
    do {
      uVar4 = local_c;
      if (0xff < local_c) {
        uVar4 = thunk_FUN_00802898(local_c);
        uVar5 = extraout_ECX_00;
      }
      (&DAT_009053a4)[uVar4] = 0;
      local_c = local_c + 1;
    } while (local_c != 0x100);
    DAT_0092d37c = '\0';
  }
  if (DAT_00905354 == '\x01') {
    local_c = 0;
    do {
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar4 = thunk_FUN_00802898(local_c);
        uVar5 = extraout_ECX_01;
      }
      uVar3 = CONCAT31((int3)((uint)(&DAT_00905370)[uVar4] >> 8),
                       *(undefined1 *)((&DAT_00905370)[uVar4] + 0xf40));
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar3 = thunk_FUN_00802898(uVar3);
        uVar5 = extraout_ECX_02;
        uVar4 = extraout_EDX_00;
      }
      *(char *)((&DAT_00905370)[uVar4] + 0xf43) = (char)uVar3;
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar4 = thunk_FUN_00802898(local_c);
        uVar5 = extraout_ECX_03;
      }
      uVar3 = CONCAT31((int3)((uint)(&DAT_00905370)[uVar4] >> 8),
                       *(undefined1 *)((&DAT_00905370)[uVar4] + 0xf41));
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar3 = thunk_FUN_00802898(uVar3);
        uVar5 = extraout_ECX_04;
        uVar4 = extraout_EDX_01;
      }
      *(char *)((&DAT_00905370)[uVar4] + 0xf44) = (char)uVar3;
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar4 = thunk_FUN_00802898(local_c);
        uVar5 = extraout_ECX_05;
      }
      uVar3 = CONCAT31((int3)((uint)(&DAT_00905370)[uVar4] >> 8),
                       *(undefined1 *)((&DAT_00905370)[uVar4] + 0xf42));
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar3 = thunk_FUN_00802898(uVar3);
        uVar5 = extraout_ECX_06;
        uVar4 = extraout_EDX_02;
      }
      iVar6 = (&DAT_00905370)[uVar4];
      *(char *)(iVar6 + 0xf45) = (char)uVar3;
      local_c = local_c + 1;
    } while (local_c != 0xc);
    local_c = 0;
    do {
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar4 = thunk_FUN_00802898(local_c);
        uVar5 = extraout_ECX_07;
        iVar6 = extraout_EDX_03;
      }
      if (*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') {
        uVar4 = local_c;
        if (0xb < local_c) {
          uVar4 = thunk_FUN_00802898(local_c);
          uVar5 = extraout_ECX_08;
          iVar6 = extraout_EDX_04;
        }
        uVar3 = (uint)((longlong)(int)uVar4 * 3);
        if ((longlong)(int)uVar3 != (longlong)(int)uVar4 * 3) {
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar5 = extraout_ECX_09;
          iVar6 = extraout_EDX_05;
        }
        if (2 < (byte)(&DAT_009084cc)[uVar3 * 4]) {
          FUN_008acf24(local_c,iVar6,uVar5);
          uVar5 = extraout_ECX_10;
          iVar6 = extraout_EDX_06;
        }
      }
      local_c = local_c + 1;
    } while (local_c != 0xc);
  }
  if (DAT_00905354 == '\x01') {
    local_c = 0;
    do {
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar4 = thunk_FUN_00802898(local_c);
      }
      if (*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') {
        uVar4 = local_c;
        if (0xc < local_c) {
          uVar4 = thunk_FUN_00802898(local_c);
        }
        *(undefined1 *)((&DAT_00905370)[uVar4] + 0x72) = 0;
      }
      local_c = local_c + 1;
    } while (local_c != 0xc);
    local_c = 0;
    do {
      uVar4 = local_c;
      if (0xc < local_c) {
        uVar4 = thunk_FUN_00802898(local_c);
      }
      if (*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') {
        uVar5 = FUN_008af2a0(local_c,'\0');
        if (((char)uVar5 == '\0') || (uVar5 = FUN_008af2a0(local_c,'\x01'), (char)uVar5 != '\0')) {
          uVar4 = local_c;
          if (0xc < local_c) {
            uVar4 = thunk_FUN_00802898(local_c);
          }
          *(undefined1 *)((&DAT_00905370)[uVar4] + 0x54) = 0;
        }
        else {
          uVar4 = local_c;
          if (0xc < local_c) {
            uVar4 = thunk_FUN_00802898(local_c);
          }
          *(undefined1 *)((&DAT_00905370)[uVar4] + 0x54) = 1;
        }
        uVar5 = FUN_008af2a0(local_c,'\x01');
        if (((char)uVar5 == '\0') || (uVar5 = FUN_008af2a0(local_c,'\0'), (char)uVar5 != '\0')) {
          uVar4 = local_c;
          if (0xc < local_c) {
            uVar4 = thunk_FUN_00802898(local_c);
          }
          *(undefined1 *)((&DAT_00905370)[uVar4] + 0x55) = 0;
        }
        else {
          uVar4 = local_c;
          if (0xc < local_c) {
            uVar4 = thunk_FUN_00802898(local_c);
          }
          *(undefined1 *)((&DAT_00905370)[uVar4] + 0x55) = 1;
        }
        uVar4 = local_c;
        if (0xc < local_c) {
          uVar4 = thunk_FUN_00802898(local_c);
        }
        *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 0;
        uVar5 = FUN_008af2a0(local_c,'\x02');
        if (((char)uVar5 != '\0') && (uVar5 = FUN_008af3f8(local_c,'\x02'), (char)uVar5 == '\0')) {
          uVar4 = local_c;
          if (0xc < local_c) {
            uVar4 = thunk_FUN_00802898(local_c);
          }
          switch(*(undefined1 *)((&DAT_00905370)[uVar4] + 0x70)) {
          case 1:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            if ((double)_DAT_008affe0 < *(double *)((&DAT_00905370)[uVar4] + 0x68)) {
              if (0xc < local_c) {
                thunk_FUN_00802898(local_c);
              }
              FUN_008c0674((uint *)"traveller.mp3");
            }
            break;
          case 2:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            if ((double)_DAT_008affe0 < *(double *)((&DAT_00905370)[uVar4] + 0x68)) {
              if (0xc < local_c) {
                thunk_FUN_00802898(local_c);
              }
              FUN_008c0674((uint *)"speeder.mp3");
            }
            break;
          case 3:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            if ((double)_DAT_008affe0 < *(double *)((&DAT_00905370)[uVar4] + 0x68)) {
              local_10 = 0;
              do {
                uVar4 = local_10;
                if (0xc < local_10) {
                  uVar4 = thunk_FUN_00802898(local_10);
                }
                if ((*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') && (local_10 != local_c)) {
                  if (DAT_0092cf94 == 0) {
LAB_008afa3e:
                    uVar4 = local_10;
                    if (0xc < local_10) {
                      uVar4 = thunk_FUN_00802898(local_10);
                    }
                    *(undefined1 *)((&DAT_00905370)[uVar4] + 0x72) = 1;
                    uVar4 = local_c;
                    if (0xff < local_c) {
                      uVar4 = thunk_FUN_00802898(local_c);
                    }
                    uVar3 = local_10;
                    if (0xc < local_10) {
                      uVar4 = thunk_FUN_00802898(uVar4);
                      uVar3 = extraout_EDX_09;
                    }
                    *(char *)((&DAT_00905370)[uVar3] + 0x71) = (char)uVar4;
                  }
                  else if (DAT_0092cf94 == 1) {
                    uVar4 = local_10;
                    if (0xb < local_10) {
                      uVar4 = thunk_FUN_00802898(local_10);
                    }
                    uVar3 = (uint)((longlong)(int)uVar4 * 3);
                    if ((longlong)(int)uVar3 != (longlong)(int)uVar4 * 3) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                    }
                    uVar3 = CONCAT31((int3)(uVar3 >> 8),(&DAT_009084d7)[uVar3 * 4]);
                    uVar4 = local_c;
                    if (0xb < local_c) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      uVar4 = extraout_EDX_07;
                    }
                    iVar6 = (int)((longlong)(int)uVar4 * 3);
                    if ((longlong)iVar6 != (longlong)(int)uVar4 * 3) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      iVar6 = extraout_EDX_08;
                    }
                    if ((char)uVar3 != (&DAT_009084d7)[iVar6 * 4]) goto LAB_008afa3e;
                  }
                }
                local_10 = local_10 + 1;
              } while (local_10 != 0xc);
              if (0xc < local_c) {
                thunk_FUN_00802898(local_c);
              }
              FUN_008c0674((uint *)"pause.mp3");
            }
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            break;
          case 4:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            break;
          case 5:
          case 6:
          case 7:
          case 8:
          case 9:
          case 0xb:
          case 0xc:
          case 0xd:
          case 0xe:
          case 0xf:
          case 0x10:
          case 0x13:
          case 0x14:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            break;
          case 10:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            if ((double)_DAT_008affe0 < *(double *)((&DAT_00905370)[uVar4] + 0x68)) {
              if (0xc < local_c) {
                thunk_FUN_00802898(local_c);
              }
              FUN_008c0674((uint *)"repeller.mp3");
            }
            break;
          case 0x11:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            uVar4 = (&DAT_00905370)[uVar4];
            uVar3 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar3 = extraout_EDX_10;
            }
            iVar6 = (&DAT_00905370)[uVar3];
            *(undefined4 *)(uVar4 + 0x1230) = *(undefined4 *)(iVar6 + 0x40);
            *(undefined4 *)(uVar4 + 0x1234) = *(undefined4 *)(iVar6 + 0x44);
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            uVar4 = (&DAT_00905370)[uVar4];
            uVar3 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar3 = extraout_EDX_11;
            }
            iVar6 = (&DAT_00905370)[uVar3];
            *(undefined4 *)(uVar4 + 0x1238) = *(undefined4 *)(iVar6 + 0x40);
            *(undefined4 *)(uVar4 + 0x123c) = *(undefined4 *)(iVar6 + 0x44);
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            if ((double)_DAT_008affe0 < *(double *)((&DAT_00905370)[uVar4] + 0x68)) {
              if (DAT_0092d15c == '\0') {
                if (_DAT_0092d160 < _DAT_008c8a4c) {
                  DAT_0092d15c = '\x01';
                }
              }
              else {
                if (0xc < local_c) {
                  thunk_FUN_00802898(local_c);
                }
                FUN_008c0674((uint *)"infernal.mp3");
                _DAT_0092d160 = (double)(_DAT_008b0054 + (float10)_DAT_008c8a4c);
                DAT_0092d15c = '\0';
              }
              uVar4 = local_c;
              if (0xc < local_c) {
                uVar4 = thunk_FUN_00802898(local_c);
              }
              *(undefined1 *)(*(int *)((&DAT_00905370)[uVar4] + 0x120c) + 0x78) = 0;
              uVar4 = local_c;
              if (0xc < local_c) {
                uVar4 = thunk_FUN_00802898(local_c);
              }
              *(undefined1 *)(*(int *)((&DAT_00905370)[uVar4] + 0x1210) + 0x78) = 0;
            }
            break;
          case 0x12:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            if ((double)_DAT_008affe0 < *(double *)((&DAT_00905370)[uVar4] + 0x68)) {
              if (DAT_0092d174 == '\0') {
                if (_DAT_0092d178 < _DAT_008c8a4c) {
                  DAT_0092d174 = '\x01';
                }
              }
              else {
                if (0xc < local_c) {
                  thunk_FUN_00802898(local_c);
                }
                FUN_008c0674((uint *)"thick.mp3");
                _DAT_0092d178 = (double)(_DAT_008b0054 + (float10)_DAT_008c8a4c);
                DAT_0092d174 = '\0';
              }
              uVar4 = local_c;
              if (0xc < local_c) {
                uVar4 = thunk_FUN_00802898(local_c);
              }
              *(undefined4 *)((&DAT_00905370)[uVar4] + 0x1240) = 1;
            }
          }
        }
        uVar5 = FUN_008af2a0(local_c,'\x02');
        if (((char)uVar5 != '\0') && (uVar5 = FUN_008af3f8(local_c,'\x02'), (char)uVar5 != '\0')) {
          uVar4 = local_c;
          if (0xc < local_c) {
            uVar4 = thunk_FUN_00802898(local_c);
          }
          switch(*(undefined1 *)((&DAT_00905370)[uVar4] + 0x70)) {
          case 1:
          case 2:
          case 4:
          case 10:
          case 0x11:
          case 0x12:
          case 0x13:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
            break;
          case 3:
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            if ((double)_DAT_008affe0 < *(double *)((&DAT_00905370)[uVar4] + 0x68)) {
              local_10 = 0;
              do {
                uVar4 = local_10;
                if (0xc < local_10) {
                  uVar4 = thunk_FUN_00802898(local_10);
                }
                if ((*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') && (local_10 != local_c)) {
                  if (DAT_0092cf94 == 0) {
LAB_008afe8f:
                    uVar4 = local_10;
                    if (0xc < local_10) {
                      uVar4 = thunk_FUN_00802898(local_10);
                    }
                    *(undefined1 *)((&DAT_00905370)[uVar4] + 0x72) = 1;
                    uVar4 = local_c;
                    if (0xff < local_c) {
                      uVar4 = thunk_FUN_00802898(local_c);
                    }
                    uVar3 = local_10;
                    if (0xc < local_10) {
                      uVar4 = thunk_FUN_00802898(uVar4);
                      uVar3 = extraout_EDX_14;
                    }
                    *(char *)((&DAT_00905370)[uVar3] + 0x71) = (char)uVar4;
                  }
                  else if (DAT_0092cf94 == 1) {
                    uVar4 = local_10;
                    if (0xb < local_10) {
                      uVar4 = thunk_FUN_00802898(local_10);
                    }
                    uVar3 = (uint)((longlong)(int)uVar4 * 3);
                    if ((longlong)(int)uVar3 != (longlong)(int)uVar4 * 3) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                    }
                    uVar3 = CONCAT31((int3)(uVar3 >> 8),(&DAT_009084d7)[uVar3 * 4]);
                    uVar4 = local_c;
                    if (0xb < local_c) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      uVar4 = extraout_EDX_12;
                    }
                    iVar6 = (int)((longlong)(int)uVar4 * 3);
                    if ((longlong)iVar6 != (longlong)(int)uVar4 * 3) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      iVar6 = extraout_EDX_13;
                    }
                    if ((char)uVar3 != (&DAT_009084d7)[iVar6 * 4]) goto LAB_008afe8f;
                  }
                }
                local_10 = local_10 + 1;
              } while (local_10 != 0xc);
            }
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)((&DAT_00905370)[uVar4] + 0x59) = 1;
          }
        }
        uVar5 = FUN_008af2a0(local_c,'\x02');
        if (((char)uVar5 == '\0') && (uVar5 = FUN_008af3f8(local_c,'\x02'), (char)uVar5 != '\0')) {
          uVar4 = local_c;
          if (0xc < local_c) {
            uVar4 = thunk_FUN_00802898(local_c);
          }
          if (*(char *)((&DAT_00905370)[uVar4] + 0x70) == '\x11') {
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)(*(int *)((&DAT_00905370)[uVar4] + 0x120c) + 0x78) = 1;
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined1 *)(*(int *)((&DAT_00905370)[uVar4] + 0x1210) + 0x78) = 1;
          }
          else if (*(char *)((&DAT_00905370)[uVar4] + 0x70) == '\x12') {
            uVar4 = local_c;
            if (0xc < local_c) {
              uVar4 = thunk_FUN_00802898(local_c);
            }
            *(undefined4 *)((&DAT_00905370)[uVar4] + 0x1240) = 0;
          }
        }
      }
      local_c = local_c + 1;
    } while (local_c != 0xc);
    cVar2 = FUN_008af524();
    if (((cVar2 == '\0') &&
        (bVar1 = FUN_0085dd8c(*(int *)(*(int *)(DAT_008c87b4 + 0x308) + 0x44),0x1b), !bVar1)) &&
       (DAT_009053bf != '\0')) {
      DAT_00905354 = '\x04';
      FUN_0089e368();
    }
  }
  return;
}

