// 008bdd54 FUN_008bdd54 size=1186

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008bdd54(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  float fVar1;
  double dVar2;
  double dVar3;
  uint uVar4;
  uint uVar5;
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
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  uint extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int iVar6;
  bool bVar7;
  undefined1 uVar8;
  uint uVar9;
  int local_1c;
  int local_18;
  uint local_14;
  uint local_10;
  int local_c;
  uint local_8;
  
  local_8 = *(int *)(DAT_0092d0dc + 4);
  local_c = 0;
  if (local_8 != 0) {
    do {
      *(undefined1 *)(local_8 + 100) = 0;
      local_8 = *(int *)(local_8 + 4);
    } while (local_8 != 0);
    local_8 = *(uint *)(DAT_0092d0dc + 4);
    while (local_8 != 0) {
      if (*(char *)(local_8 + 100) == '\0') {
        *(undefined1 *)(local_8 + 100) = 1;
        FUN_0086cdb8(*(int **)(*(int *)(local_8 + 0x38) + 0x44),0,param_3,
                     (int)((_DAT_008be1f8 * (float)_DAT_008c8a44 * (float)_DAT_00905368) /
                           _DAT_008be1fc +
                          *(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)));
        local_10 = FUN_00802b54();
        if ((int)local_10 >> 0x1f != extraout_EDX) {
          local_10 = thunk_FUN_00802898(local_10);
        }
        uVar4 = FUN_00802b54();
        if ((int)uVar4 >> 0x1f != extraout_EDX_00) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        if ((int)local_10 <= (int)uVar4) {
          local_18 = (uVar4 - local_10) + 1;
          do {
            local_14 = FUN_00802b54();
            if ((int)local_14 >> 0x1f != extraout_EDX_01) {
              local_14 = thunk_FUN_00802898(local_14);
            }
            uVar4 = FUN_00802b54();
            if ((int)uVar4 >> 0x1f != extraout_EDX_02) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            if ((int)local_14 <= (int)uVar4) {
              local_1c = (uVar4 - local_14) + 1;
              do {
                if ((((-1 < (int)local_10) && ((int)local_10 < 0x260)) && (-1 < (int)local_14)) &&
                   ((int)local_14 < 0x198)) {
                  uVar4 = (uint)((longlong)(int)local_14 * 0x260);
                  if ((longlong)(int)uVar4 != (longlong)(int)local_14 * 0x260) {
                    uVar4 = thunk_FUN_00802898(uVar4);
                  }
                  uVar5 = uVar4 + local_10;
                  if (SCARRY4(uVar4,local_10)) {
                    uVar5 = thunk_FUN_00802898(uVar5);
                  }
                  if (0x3c8ff < uVar5) {
                    uVar5 = thunk_FUN_00802898(uVar5);
                  }
                  (&DAT_008c8a54)[uVar5] = 0xff;
                }
                local_14 = local_14 + 1;
                local_1c = local_1c + -1;
              } while (local_1c != 0);
            }
            local_10 = local_10 + 1;
            local_18 = local_18 + -1;
          } while (local_18 != 0);
        }
        local_10 = 0;
        do {
          uVar4 = local_10;
          if (0xc < local_10) {
            uVar4 = thunk_FUN_00802898(local_10);
          }
          if (*(char *)((&DAT_00905370)[uVar4] + 4) != '\0') {
            uVar4 = local_10;
            if (0xc < local_10) {
              uVar4 = thunk_FUN_00802898(local_10);
            }
            dVar2 = (*(double *)((&DAT_00905370)[uVar4] + 0x20) -
                    (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                    (double)_DAT_008be200;
            uVar4 = local_10;
            if (0xc < local_10) {
              uVar4 = thunk_FUN_00802898(local_10);
            }
            dVar3 = (*(double *)((&DAT_00905370)[uVar4] + 0x28) -
                    (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                    (double)_DAT_008be200 + (double)_DAT_008be20c;
            if ((SQRT(dVar2 * dVar2 + dVar3 * dVar3) < (double)_DAT_008be218) &&
               (*(uint *)(local_8 + 0x50) != local_10)) {
              uVar4 = local_10;
              if (0xc < local_10) {
                uVar4 = thunk_FUN_00802898(local_10);
              }
              FUN_0089e114((&DAT_00905370)[uVar4]);
            }
            local_14 = 0;
            do {
              uVar4 = local_14;
              if (4 < local_14) {
                uVar4 = thunk_FUN_00802898(local_14);
              }
              uVar5 = local_10;
              if (0xc < local_10) {
                uVar4 = thunk_FUN_00802898(uVar4);
                uVar5 = extraout_EDX_03;
              }
              if (*(char *)((&DAT_00905370)[uVar5] + 0x200 + uVar4) != '\0') {
                uVar4 = local_14;
                if (4 < local_14) {
                  uVar4 = thunk_FUN_00802898(local_14);
                }
                uVar5 = local_10;
                if (0xc < local_10) {
                  uVar4 = thunk_FUN_00802898(uVar4);
                  uVar5 = extraout_EDX_04;
                }
                dVar2 = (*(double *)((&DAT_00905370)[uVar5] + 0x208 + uVar4 * 8) -
                        (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)) +
                        (double)_DAT_008be200;
                uVar4 = local_14;
                if (4 < local_14) {
                  uVar4 = thunk_FUN_00802898(local_14);
                }
                uVar5 = local_10;
                if (0xc < local_10) {
                  uVar4 = thunk_FUN_00802898(uVar4);
                  uVar5 = extraout_EDX_05;
                }
                dVar3 = (*(double *)((&DAT_00905370)[uVar5] + 0x230 + uVar4 * 8) -
                        (double)*(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x1c)) +
                        (double)_DAT_008be200 + (double)_DAT_008be20c;
                if ((SQRT(dVar2 * dVar2 + dVar3 * dVar3) < (double)_DAT_008be218) &&
                   (*(uint *)(local_8 + 0x50) != local_10)) {
                  uVar4 = local_10;
                  if (0xc < local_10) {
                    uVar4 = thunk_FUN_00802898(local_10);
                  }
                  FUN_0089e340((&DAT_00905370)[uVar4],local_14);
                }
              }
              local_14 = local_14 + 1;
            } while (local_14 != 5);
          }
          local_10 = local_10 + 1;
          uVar8 = SBORROW4(local_10,0xc);
        } while (local_10 != 0xc);
        uVar9 = 0;
        uVar5 = 4;
        uVar4 = FUN_00802b54();
        uVar4 = FUN_008057f8(uVar4,extraout_EDX_06,extraout_ECX_00,uVar5,uVar9);
        param_3 = extraout_ECX_01;
        iVar6 = extraout_EDX_07;
        if ((bool)uVar8) {
          uVar4 = thunk_FUN_00802898(uVar4);
          param_3 = extraout_ECX_02;
          iVar6 = extraout_EDX_08;
        }
        if ((int)uVar4 >> 0x1f != iVar6) {
          uVar4 = thunk_FUN_00802898(uVar4);
          param_3 = extraout_ECX_03;
        }
        *(uint *)(local_8 + 0x60) = uVar4;
        iVar6 = *(int *)(local_8 + 0x60);
        if (iVar6 == 0) {
          FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"digger1");
          param_3 = extraout_ECX_04;
        }
        else if (iVar6 == 1) {
LAB_008be16c:
          FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"digger2");
          param_3 = extraout_ECX_05;
        }
        else if (iVar6 == 2) {
          FUN_0087783c(*(int *)(*(int *)(local_8 + 0x38) + 0x90),(uint *)"digger3");
          param_3 = extraout_ECX_06;
        }
        else if (iVar6 == 3) goto LAB_008be16c;
        iVar6 = *(int *)(*(int *)(local_8 + 0x38) + 0x44);
        fVar1 = *(float *)(iVar6 + 0x18);
        uVar4 = CONCAT22((short)((uint)iVar6 >> 0x10),
                         (ushort)(fVar1 < _DAT_008be24c) << 8 |
                         (ushort)(NAN(fVar1) || NAN(_DAT_008be24c)) << 10 |
                         (ushort)(fVar1 == _DAT_008be24c) << 0xe);
        if (fVar1 >= _DAT_008be24c && (fVar1 == _DAT_008be24c) == 0) {
          FUN_00894bb8(DAT_0092d0dc,local_c);
          local_c = 0;
          uVar4 = *(uint *)(DAT_0092d0dc + 4);
          param_3 = extraout_ECX_07;
          local_8 = uVar4;
        }
        if (local_8 != 0) {
          bVar7 = SCARRY4(local_c,1);
          local_c = local_c + 1;
          if (bVar7) {
            thunk_FUN_00802898(uVar4);
            param_3 = extraout_ECX_08;
          }
          local_8 = *(uint *)(local_8 + 4);
        }
      }
      else {
        bVar7 = SCARRY4(local_c,1);
        local_c = local_c + 1;
        if (bVar7) {
          thunk_FUN_00802898(local_8);
          param_3 = extraout_ECX;
        }
        local_8 = *(uint *)(local_8 + 4);
      }
    }
  }
  return;
}

