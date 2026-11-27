// 008a1894 FUN_008a1894 size=2618

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a1894(undefined4 *param_1,byte *param_2,char *param_3,int *param_4,int *param_5,
                 uint *param_6,uint *param_7,double *param_8)

{
  char cVar1;
  undefined3 uVar5;
  int iVar2;
  uint uVar3;
  uint uVar4;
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
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 uVar6;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 extraout_EDX_01;
  uint extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  uint extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 uVar7;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  float10 fVar9;
  undefined4 uStack_140;
  byte local_124 [256];
  uint local_24;
  uint *local_20;
  uint local_1c;
  uint local_18;
  byte *local_14;
  undefined4 *local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_20 = (uint *)0x0;
  _uStack_140 = (double)CONCAT44(&LAB_008a22fa,*in_FS_OFFSET);
  *in_FS_OFFSET = &uStack_140;
  local_14 = param_2;
  local_10 = param_1;
  local_8 = param_3;
  if (DAT_0090855c != '\0') {
    switch(*param_2) {
    case 0:
      *param_2 = 1;
      uVar3 = FUN_00802b54();
      local_24 = FUN_0080317c(uVar3);
      *param_8 = (double)(_DAT_008a2310 / (float)_DAT_00905368 +
                         (float)(int)local_24 / _DAT_008a230c);
      break;
    case 1:
      *param_8 = *param_8 - _DAT_008c8a44;
      if (*param_8 < (double)_DAT_008a2310) {
        *param_2 = 2;
        *(undefined4 *)param_8 = 0;
        *(undefined4 *)((int)param_8 + 4) = 0;
        uVar3 = FUN_0080317c(0xb);
        if (0xff < uVar3) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        *local_8 = (char)uVar3;
        uVar5 = (undefined3)((uint)local_8 >> 8);
        cVar1 = *local_8 + -9;
        if (cVar1 == '\0') {
          bVar8 = SCARRY4(DAT_0092d394,1);
          DAT_0092d394 = DAT_0092d394 + 1;
          if (bVar8) {
            thunk_FUN_00802898(CONCAT31(uVar5,cVar1));
          }
          uVar3 = DAT_0092d394 + _DAT_0092d398;
          if (SCARRY4(DAT_0092d394,_DAT_0092d398)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          if (DAT_0092d39c <= (int)uVar3) {
            uVar3 = FUN_0080317c(9);
            if (0xff < uVar3) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            *local_8 = (char)uVar3;
          }
        }
        else {
          cVar1 = *local_8 + -10;
          if (cVar1 == '\0') {
            bVar8 = SCARRY4(_DAT_0092d398,1);
            _DAT_0092d398 = _DAT_0092d398 + 1;
            if (bVar8) {
              thunk_FUN_00802898(CONCAT31(uVar5,cVar1));
            }
            uVar3 = DAT_0092d394 + _DAT_0092d398;
            if (SCARRY4(DAT_0092d394,_DAT_0092d398)) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            if (DAT_0092d39c <= (int)uVar3) {
              uVar3 = FUN_0080317c(9);
              if (0xff < uVar3) {
                uVar3 = thunk_FUN_00802898(uVar3);
              }
              *local_8 = (char)uVar3;
            }
          }
        }
        iVar2 = FUN_0080317c(0x224);
        uVar3 = iVar2 + 0x1e;
        if (SCARRY4(iVar2,0x1e)) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        *param_7 = uVar3;
        iVar2 = FUN_0080317c(0x15c);
        uVar3 = iVar2 + 0x1e;
        uVar6 = extraout_ECX;
        if (SCARRY4(iVar2,0x1e)) {
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar6 = extraout_ECX_00;
        }
        *param_6 = uVar3;
        uVar3 = *param_7 + 0x10;
        if (SCARRY4(*param_7,0x10)) {
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar6 = extraout_ECX_01;
        }
        uVar4 = uVar3 - 1;
        if (SBORROW4(uVar3,1)) {
          uVar4 = thunk_FUN_00802898(uVar4);
          uVar6 = extraout_ECX_02;
        }
        local_24 = uVar4;
        FUN_0086cdb8(*(int **)(*param_5 + 0x44),0,uVar6,(int)(float)(int)uVar4);
        uVar3 = *param_6 + 0x10;
        uVar6 = extraout_ECX_03;
        if (SCARRY4(*param_6,0x10)) {
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar6 = extraout_ECX_04;
        }
        uVar4 = uVar3 + 0x28;
        if (SCARRY4(uVar3,0x28)) {
          uVar4 = thunk_FUN_00802898(uVar4);
          uVar6 = extraout_ECX_05;
        }
        uVar3 = uVar4 + 1;
        if (SCARRY4(uVar4,1)) {
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar6 = extraout_ECX_06;
        }
        local_24 = uVar3;
        FUN_0086cdb8(*(int **)(*param_5 + 0x44),1,uVar6,(int)(float)(int)uVar3);
        FUN_0087783c(*(int *)(*param_5 + 0x90),(uint *)&DAT_008a231c);
        (**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,1);
        uVar3 = *param_7 + 0x10;
        uVar6 = extraout_ECX_07;
        if (SCARRY4(*param_7,0x10)) {
          _uStack_140 = (double)CONCAT44(0x8a1b0d,uStack_140);
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar6 = extraout_ECX_08;
        }
        _uStack_140 = (double)CONCAT44((float)(int)uVar3,0x8a1b29);
        local_24 = uVar3;
        FUN_0086cdb8(*(int **)(*param_4 + 0x44),0,uVar6,(int)(float)(int)uVar3);
        uVar3 = *param_6 + 0x10;
        uVar6 = extraout_ECX_09;
        if (SCARRY4(*param_6,0x10)) {
          _uStack_140 = (double)CONCAT44(0x8a1b38,uStack_140);
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar6 = extraout_ECX_10;
        }
        uVar4 = uVar3 + 0x28;
        if (SCARRY4(uVar3,0x28)) {
          _uStack_140 = (double)CONCAT44(0x8a1b42,uStack_140);
          uVar4 = thunk_FUN_00802898(uVar4);
          uVar6 = extraout_ECX_11;
        }
        _uStack_140 = (double)CONCAT44((float)(int)uVar4,0x8a1b61);
        local_24 = uVar4;
        FUN_0086cdb8(*(int **)(*param_4 + 0x44),1,uVar6,(int)(float)(int)uVar4);
        _uStack_140 = (double)CONCAT44(local_124 + 0x120,0x8a1b67);
        FUN_008a0df4();
        _uStack_140 = (double)(*(float *)(*(int *)(*param_5 + 0x44) + 0x18) - _DAT_008a2320);
        FUN_008c0674((uint *)"bonus.mp3");
      }
      break;
    case 2:
      *param_8 = *param_8 + _DAT_008c8a44;
      local_18 = FUN_00802b54();
      if ((int)local_18 >> 0x1f != extraout_EDX) {
        local_18 = thunk_FUN_00802898(local_18);
      }
      if ((*(char *)(*param_4 + 100) == '\0') && (0x48 < (int)local_18)) {
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,1);
        *local_14 = 3;
        *local_10 = DAT_008c8a4c;
        local_10[1] = DAT_008c8a50;
      }
      if ((int)local_18 < 0x90) {
        FUN_00803598((int)local_18 / 3,(char *)local_124);
        FUN_00804b98((int *)&local_20,local_124);
        iVar2 = FUN_00804bf4((int)local_20);
        if (iVar2 < 2) {
          FUN_00804c40((int *)&local_20,(undefined4 *)&DAT_008a2344,local_20);
        }
        FUN_0087783c(*(int *)(*param_5 + 0x90),local_20);
      }
      else {
        uVar3 = FUN_00802b54();
        local_24 = FUN_0080317c(uVar3);
        *param_8 = (double)(_DAT_008a234c / (float)_DAT_00905368 +
                           (float)(int)local_24 / _DAT_008a230c);
        *local_14 = 4;
        (**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,0);
      }
      break;
    case 3:
      *param_8 = *param_8 + _DAT_008c8a44;
      local_18 = FUN_00802b54();
      if ((int)local_18 >> 0x1f != extraout_EDX_00) {
        local_18 = thunk_FUN_00802898(local_18);
      }
      FUN_008a1028();
      if ((int)local_18 < 0x90) {
        FUN_00803598((int)local_18 / 3,(char *)local_124);
        FUN_00804b98((int *)&local_20,local_124);
        iVar2 = FUN_00804bf4((int)local_20);
        if (iVar2 < 2) {
          FUN_00804c40((int *)&local_20,(undefined4 *)&DAT_008a2344,local_20);
        }
        FUN_0087783c(*(int *)(*param_5 + 0x90),local_20);
      }
      else {
        uVar3 = FUN_00802b54();
        local_24 = FUN_0080317c(uVar3);
        *param_8 = (double)(_DAT_008a234c / (float)_DAT_00905368 +
                           (float)(int)local_24 / _DAT_008a230c);
        *local_14 = 4;
        (**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,0);
      }
      break;
    case 4:
      *param_8 = *param_8 - _DAT_008c8a44;
      FUN_008a1028();
      if (*param_8 < (double)_DAT_008a2310) {
        *local_14 = 5;
        *param_8 = (double)(_DAT_008a2350 / (float)_DAT_00905368);
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,0);
      }
      break;
    case 5:
      *param_8 = *param_8 - _DAT_008c8a44;
      FUN_008a1028();
      if (*param_8 < (double)_DAT_008a2310) {
        *local_14 = 6;
        *param_8 = (double)(_DAT_008a2350 / (float)_DAT_00905368);
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,1);
      }
      break;
    case 6:
      *param_8 = *param_8 - _DAT_008c8a44;
      FUN_008a1028();
      if (*param_8 < (double)_DAT_008a2310) {
        *local_14 = 7;
        *param_8 = (double)(_DAT_008a2350 / (float)_DAT_00905368);
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,0);
      }
      break;
    case 7:
      *param_8 = *param_8 - _DAT_008c8a44;
      FUN_008a1028();
      if (*param_8 < (double)_DAT_008a2310) {
        *local_14 = 8;
        *param_8 = (double)(_DAT_008a2350 / (float)_DAT_00905368);
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,1);
      }
      break;
    case 8:
      *param_8 = *param_8 - _DAT_008c8a44;
      FUN_008a1028();
      if (*param_8 < (double)_DAT_008a2310) {
        *local_14 = 9;
        *param_8 = (double)(_DAT_008a2350 / (float)_DAT_00905368);
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,0);
      }
      break;
    case 9:
      *param_8 = *param_8 - _DAT_008c8a44;
      FUN_008a1028();
      if (*param_8 < (double)_DAT_008a2310) {
        *local_14 = 10;
        *param_8 = (double)(_DAT_008a2350 / (float)_DAT_00905368);
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,1);
      }
      break;
    case 10:
      *param_8 = *param_8 - _DAT_008c8a44;
      FUN_008a1028();
      if (*param_8 < (double)_DAT_008a2310) {
        (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,0);
        *local_14 = 0;
        uVar5 = (undefined3)((uint)local_8 >> 8);
        cVar1 = *local_8 + -9;
        if (cVar1 == '\0') {
          bVar8 = SBORROW4(DAT_0092d394,1);
          DAT_0092d394 = DAT_0092d394 + -1;
          if (bVar8) {
            thunk_FUN_00802898(CONCAT31(uVar5,cVar1));
          }
        }
        else {
          cVar1 = *local_8 + -10;
          if ((cVar1 == '\0') &&
             (bVar8 = SBORROW4(_DAT_0092d398,1), _DAT_0092d398 = _DAT_0092d398 + -1, bVar8)) {
            thunk_FUN_00802898(CONCAT31(uVar5,cVar1));
          }
        }
      }
    }
    if ((2 < *local_14) && (*local_14 < 10)) {
      local_18 = 0;
      do {
        uVar3 = local_18;
        if (0xc < local_18) {
          uVar3 = thunk_FUN_00802898(local_18);
        }
        if (*(char *)((&DAT_00905370)[uVar3] + 4) != '\0') {
          uVar3 = *param_7 + 7;
          if (SCARRY4(*param_7,7)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          fVar9 = (float10)(int)uVar3;
          uVar4 = local_18;
          local_24 = uVar3;
          if (0xc < local_18) {
            uVar4 = thunk_FUN_00802898(local_18);
          }
          if ((float10)*(double *)((&DAT_00905370)[uVar4] + 0x30) < fVar9) {
            uVar3 = *param_7 - 9;
            if (SBORROW4(*param_7,9)) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            fVar9 = (float10)(int)uVar3;
            uVar3 = local_18;
            if (0xc < local_18) {
              uVar3 = thunk_FUN_00802898(local_18);
            }
            if (fVar9 < (float10)*(double *)((&DAT_00905370)[uVar3] + 0x30)) {
              uVar3 = *param_6 + 9;
              if (SCARRY4(*param_6,9)) {
                uVar3 = thunk_FUN_00802898(uVar3);
              }
              fVar9 = (float10)(int)uVar3;
              uVar3 = local_18;
              if (0xc < local_18) {
                uVar3 = thunk_FUN_00802898(local_18);
              }
              if ((float10)*(double *)((&DAT_00905370)[uVar3] + 0x38) < fVar9) {
                uVar3 = *param_6 - 7;
                if (SBORROW4(*param_6,7)) {
                  uVar3 = thunk_FUN_00802898(uVar3);
                }
                fVar9 = (float10)(int)uVar3;
                uVar3 = local_18;
                if (0xc < local_18) {
                  uVar3 = thunk_FUN_00802898(local_18);
                }
                if (fVar9 < (float10)*(double *)((&DAT_00905370)[uVar3] + 0x38)) {
                  (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,0);
                  (**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,0);
                  *local_14 = 0;
                  local_9 = 0xff;
                  FUN_0089f610(local_18,extraout_EDX_01,extraout_ECX_12,(int)(local_124 + 0x120));
                }
              }
            }
          }
          local_1c = 0;
          do {
            uVar3 = local_1c;
            if (4 < local_1c) {
              uVar3 = thunk_FUN_00802898(local_1c);
            }
            uVar4 = local_18;
            if (0xc < local_18) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar4 = extraout_EDX_02;
            }
            if (*(char *)((&DAT_00905370)[uVar4] + 0x200 + uVar3) != '\0') {
              uVar3 = *param_7 + 7;
              if (SCARRY4(*param_7,7)) {
                uVar3 = thunk_FUN_00802898(uVar3);
              }
              fVar9 = (float10)(int)uVar3;
              uVar4 = local_1c;
              local_24 = uVar3;
              if (4 < local_1c) {
                uVar4 = thunk_FUN_00802898(local_1c);
              }
              uVar3 = local_18;
              if (0xc < local_18) {
                uVar4 = thunk_FUN_00802898(uVar4);
                uVar3 = extraout_EDX_03;
              }
              if ((float10)*(double *)((&DAT_00905370)[uVar3] + 0x208 + uVar4 * 8) < fVar9) {
                uVar3 = *param_7 - 9;
                if (SBORROW4(*param_7,9)) {
                  uVar3 = thunk_FUN_00802898(uVar3);
                }
                fVar9 = (float10)(int)uVar3;
                uVar3 = local_1c;
                if (4 < local_1c) {
                  uVar3 = thunk_FUN_00802898(local_1c);
                }
                uVar4 = local_18;
                if (0xc < local_18) {
                  uVar3 = thunk_FUN_00802898(uVar3);
                  uVar4 = extraout_EDX_04;
                }
                if (fVar9 < (float10)*(double *)((&DAT_00905370)[uVar4] + 0x208 + uVar3 * 8)) {
                  uVar3 = *param_6 + 9;
                  if (SCARRY4(*param_6,9)) {
                    uVar3 = thunk_FUN_00802898(uVar3);
                  }
                  fVar9 = (float10)(int)uVar3;
                  uVar3 = local_1c;
                  if (4 < local_1c) {
                    uVar3 = thunk_FUN_00802898(local_1c);
                  }
                  uVar4 = local_18;
                  if (0xc < local_18) {
                    uVar3 = thunk_FUN_00802898(uVar3);
                    uVar4 = extraout_EDX_05;
                  }
                  if ((float10)*(double *)((&DAT_00905370)[uVar4] + 0x230 + uVar3 * 8) < fVar9) {
                    uVar3 = *param_6 - 7;
                    if (SBORROW4(*param_6,7)) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                    }
                    fVar9 = (float10)(int)uVar3;
                    uVar3 = local_1c;
                    if (4 < local_1c) {
                      uVar3 = thunk_FUN_00802898(local_1c);
                    }
                    uVar4 = local_18;
                    if (0xc < local_18) {
                      uVar3 = thunk_FUN_00802898(uVar3);
                      uVar4 = extraout_EDX_06;
                    }
                    if (fVar9 < (float10)*(double *)((&DAT_00905370)[uVar4] + 0x230 + uVar3 * 8)) {
                      (**(code **)(*(int *)*param_4 + 0x3c))((int *)*param_4,0);
                      (**(code **)(*(int *)*param_5 + 0x3c))((int *)*param_5,0);
                      *local_14 = 0;
                      uVar3 = local_1c;
                      uVar6 = extraout_ECX_13;
                      uVar7 = extraout_EDX_07;
                      if (0xff < local_1c) {
                        uVar3 = thunk_FUN_00802898(local_1c);
                        uVar6 = extraout_ECX_14;
                        uVar7 = extraout_EDX_08;
                      }
                      local_9 = (undefined1)uVar3;
                      FUN_0089f610(local_18,uVar7,uVar6,(int)(local_124 + 0x120));
                    }
                  }
                }
              }
            }
            local_1c = local_1c + 1;
          } while (local_1c != 5);
        }
        local_18 = local_18 + 1;
      } while (local_18 != 0xc);
    }
  }
  *in_FS_OFFSET = uStack_140;
  _uStack_140 = (double)CONCAT44(0x8a22f9,uStack_140);
  FUN_00804934((int *)&local_20);
  return;
}

