// 008be250 FUN_008be250 size=553

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008be250(void)

{
  float fVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar5;
  undefined4 extraout_ECX_01;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined4 extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int iVar6;
  int extraout_EDX_07;
  bool bVar7;
  undefined1 uVar8;
  int iVar9;
  int local_18;
  uint local_10;
  int local_c;
  uint local_8;
  
  local_8 = *(int *)(DAT_0092d0e0 + 4);
  local_c = 0;
  if (local_8 != 0) {
    do {
      *(undefined1 *)(local_8 + 100) = 0;
      local_8 = *(int *)(local_8 + 4);
    } while (local_8 != 0);
    local_8 = *(uint *)(DAT_0092d0e0 + 4);
    while (local_8 != 0) {
      if (*(char *)(local_8 + 100) == '\0') {
        *(undefined1 *)(local_8 + 100) = 1;
        uVar2 = FUN_00802b54();
        uVar5 = extraout_ECX;
        if ((int)uVar2 >> 0x1f != extraout_EDX) {
          thunk_FUN_00802898(uVar2);
          uVar5 = extraout_ECX_00;
        }
        FUN_0086cdb8(*(int **)(*(int *)(local_8 + 0x38) + 0x44),0,uVar5,
                     (int)((_DAT_008be47c * (float)_DAT_008c8a44 * (float)_DAT_00905368) /
                           _DAT_008be480 +
                          *(float *)(*(int *)(*(int *)(local_8 + 0x38) + 0x44) + 0x18)));
        local_10 = FUN_00802b54();
        if ((int)local_10 >> 0x1f != extraout_EDX_00) {
          local_10 = thunk_FUN_00802898(local_10);
        }
        uVar2 = FUN_00802b54();
        if ((int)uVar2 >> 0x1f != extraout_EDX_01) {
          uVar2 = thunk_FUN_00802898(uVar2);
        }
        if ((int)local_10 <= (int)uVar2) {
          local_18 = (uVar2 - local_10) + 1;
          do {
            if ((-1 < (int)local_10) && ((int)local_10 < 0x260)) {
              FUN_00802b54();
              if ((extraout_EDX_02 == 0) || (-1 < extraout_EDX_02)) {
                uVar2 = FUN_00802b54();
                uVar8 = false;
                if (extraout_EDX_03 == 0) {
                  uVar8 = SBORROW4(uVar2,0x198);
                  if (uVar2 < 0x198) {
LAB_008be3be:
                    iVar9 = 0x260;
                    iVar3 = FUN_00802b54();
                    uVar2 = FUN_00805758(iVar3,extraout_EDX_04,extraout_ECX_01,iVar9);
                    iVar3 = extraout_EDX_05;
                    if ((bool)uVar8) {
                      uVar2 = thunk_FUN_00802898(uVar2);
                      iVar3 = extraout_EDX_06;
                    }
                    uVar4 = local_10 + uVar2;
                    iVar9 = ((int)local_10 >> 0x1f) + iVar3;
                    iVar6 = iVar9 + (uint)CARRY4(local_10,uVar2);
                    if (SCARRY4((int)local_10 >> 0x1f,iVar3) !=
                        SCARRY4(iVar9,(uint)CARRY4(local_10,uVar2))) {
                      uVar4 = thunk_FUN_00802898(uVar4);
                      iVar6 = extraout_EDX_07;
                    }
                    if (iVar6 != 0 || 0x3c8ff < uVar4) {
                      uVar4 = thunk_FUN_00802898(uVar4);
                    }
                    (&DAT_008c8a54)[uVar4] = 0xc;
                  }
                }
                else if (extraout_EDX_03 < 0) goto LAB_008be3be;
              }
            }
            local_10 = local_10 + 1;
            local_18 = local_18 + -1;
          } while (local_18 != 0);
        }
        iVar3 = *(int *)(*(int *)(local_8 + 0x38) + 0x44);
        fVar1 = *(float *)(iVar3 + 0x18);
        uVar2 = CONCAT22((short)((uint)iVar3 >> 0x10),
                         (ushort)(fVar1 < _DAT_008be484) << 8 |
                         (ushort)(NAN(fVar1) || NAN(_DAT_008be484)) << 10 |
                         (ushort)(fVar1 == _DAT_008be484) << 0xe);
        if (fVar1 >= _DAT_008be484 && (fVar1 == _DAT_008be484) == 0) {
          FUN_00894bb8(DAT_0092d0e0,local_c);
          local_c = 0;
          uVar2 = *(uint *)(DAT_0092d0e0 + 4);
          local_8 = uVar2;
        }
        if (local_8 != 0) {
          bVar7 = SCARRY4(local_c,1);
          local_c = local_c + 1;
          if (bVar7) {
            thunk_FUN_00802898(uVar2);
          }
          local_8 = *(uint *)(local_8 + 4);
        }
      }
      else {
        bVar7 = SCARRY4(local_c,1);
        local_c = local_c + 1;
        if (bVar7) {
          thunk_FUN_00802898(local_8);
        }
        local_8 = *(uint *)(local_8 + 4);
      }
    }
  }
  return;
}

