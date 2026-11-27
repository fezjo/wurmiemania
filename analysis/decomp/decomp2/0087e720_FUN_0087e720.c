// 0087e720 FUN_0087e720 size=700

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0087e720(int param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int *piVar3;
  int iVar4;
  char cVar5;
  int *piVar6;
  int *piVar7;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar9;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  undefined1 auStack_10 [12];
  
  if (*(int *)(param_1 + 0x60) != 0) {
    uVar1 = *(undefined1 *)(param_4 + 0x5a);
    if (*(char *)(param_1 + 0x76) != '\0') {
      *(char *)(param_4 + 0x5a) = *(char *)(param_1 + 0x76);
    }
    if (param_2 == param_3) {
      piVar6 = *(int **)(*(int *)(*(int *)(param_1 + 0x60) + 8) + param_2 * 4);
      if ((char)piVar6[0x19] != '\0') {
        puStack_24 = (undefined1 *)0x87e770;
        FUN_0087e3fc(piVar6,param_4);
      }
    }
    else if (param_2 < param_3) {
      uVar2 = *(undefined1 *)(param_4 + 0x59);
      if (*(char *)(param_1 + 0x75) != '\0') {
        *(char *)(param_4 + 0x59) = *(char *)(param_1 + 0x75);
      }
      if (*(char *)(param_4 + 0x59) == '\x01') {
        iVar4 = *(int *)(*(int *)(param_1 + 0x60) + 8);
        if (param_2 <= param_3) {
          local_14 = (param_3 - param_2) + 1;
          do {
            piVar6 = *(int **)(iVar4 + param_2 * 4);
            if ((char)piVar6[0x19] != '\0') {
              puStack_24 = (undefined1 *)0x87e7ce;
              FUN_0087e3fc(piVar6,param_4);
            }
            param_2 = param_2 + 1;
            local_14 = local_14 + -1;
          } while (local_14 != 0);
        }
      }
      else {
        if ((byte)(*(char *)(param_4 + 0x59) - 2U) < 3) {
          puStack_24 = (undefined1 *)0x87e7e5;
          piVar6 = FUN_0086ab7c((int *)PTR_PTR_00869af0,'\x01',param_3);
          puStack_24 = (undefined1 *)0x87e7f4;
          piVar7 = FUN_00868be4((int *)PTR_PTR_00867fd4,'\x01',extraout_ECX);
          piVar6[4] = param_3 + 1;
          piVar7[5] = param_3 + 1;
          puStack_28 = &LAB_0087e9ad;
          uStack_2c = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_2c;
          cVar5 = *(char *)(param_4 + 0x59);
          if (cVar5 == '\x02') {
            puStack_24 = auStack_10 + 0xc;
            if (param_2 <= param_3) {
              local_14 = (param_3 - param_2) + 1;
              puStack_24 = auStack_10 + 0xc;
              do {
                piVar3 = *(int **)(*(int *)(*(int *)(param_1 + 0x60) + 8) + param_2 * 4);
                fVar9 = in_ST0;
                if ((char)piVar3[0x19] != '\0') {
                  FUN_00868c54((int)piVar7,piVar3);
                  fVar9 = in_ST1;
                  in_ST1 = in_ST2;
                  in_ST2 = in_ST3;
                  in_ST3 = in_ST4;
                  in_ST4 = in_ST5;
                  in_ST5 = in_ST6;
                  in_ST6 = in_ST7;
                  FUN_0087d47c(piVar3);
                  in_ST7 = in_ST6;
                  FUN_0086ac04(piVar6,extraout_EDX_00,extraout_ECX_01,
                               (float)(in_ST0 + (float10)_DAT_0087e9e4));
                }
                param_2 = param_2 + 1;
                local_14 = local_14 + -1;
                in_ST0 = fVar9;
              } while (local_14 != 0);
            }
          }
          else if (cVar5 == '\x03') {
            puStack_24 = auStack_10 + 0xc;
            if (param_2 <= param_3) {
              local_14 = (param_3 - param_2) + 1;
              puStack_24 = auStack_10 + 0xc;
              do {
                piVar3 = *(int **)(*(int *)(*(int *)(param_1 + 0x60) + 8) + param_2 * 4);
                fVar9 = in_ST0;
                if ((char)piVar3[0x19] != '\0') {
                  cVar5 = (**(code **)(*piVar3 + 0x40))();
                  if (cVar5 == '\0') {
                    FUN_0087e3fc(piVar3,param_4);
                    fVar9 = in_ST0;
                  }
                  else {
                    FUN_00868c54((int)piVar7,piVar3);
                    fVar9 = in_ST1;
                    in_ST1 = in_ST2;
                    in_ST2 = in_ST3;
                    in_ST3 = in_ST4;
                    in_ST4 = in_ST5;
                    in_ST5 = in_ST6;
                    in_ST6 = in_ST7;
                    FUN_0087d47c(piVar3);
                    in_ST7 = in_ST6;
                    FUN_0086ac04(piVar6,extraout_EDX,extraout_ECX_00,
                                 (float)(in_ST0 + (float10)_DAT_0087e9e4));
                  }
                }
                param_2 = param_2 + 1;
                local_14 = local_14 + -1;
                in_ST0 = fVar9;
              } while (local_14 != 0);
            }
          }
          else if (cVar5 == '\x04') {
            puStack_24 = auStack_10 + 0xc;
            if (param_2 <= param_3) {
              local_14 = (param_3 - param_2) + 1;
              puStack_24 = auStack_10 + 0xc;
              do {
                piVar3 = *(int **)(*(int *)(*(int *)(param_1 + 0x60) + 8) + param_2 * 4);
                fVar9 = in_ST0;
                if ((char)piVar3[0x19] != '\0') {
                  FUN_00868c54((int)piVar7,piVar3);
                  fVar9 = in_ST1;
                  in_ST1 = in_ST2;
                  in_ST2 = in_ST3;
                  in_ST3 = in_ST4;
                  in_ST4 = in_ST5;
                  in_ST5 = in_ST6;
                  in_ST6 = in_ST7;
                  FUN_0087d47c(piVar3);
                  in_ST7 = in_ST6;
                  FUN_0086ac04(piVar6,extraout_EDX_01,extraout_ECX_02,
                               (float)((float10)_DAT_0087e9e8 - in_ST0));
                }
                param_2 = param_2 + 1;
                local_14 = local_14 + -1;
                in_ST0 = fVar9;
              } while (local_14 != 0);
            }
          }
          else {
            puStack_24 = auStack_10 + 0xc;
            FUN_00804914("Assertion failure");
          }
          iVar4 = piVar6[2];
          if (0 < iVar4) {
            if (1 < iVar4) {
              FUN_00869d0c(0,iVar4 + -1,(int)piVar6,(int)piVar7);
            }
            iVar4 = piVar7[2];
            iVar8 = piVar7[3] + -1;
            if (-1 < iVar8) {
              do {
                FUN_0087e3fc(*(int **)(iVar4 + iVar8 * 4),param_4);
                iVar8 = iVar8 + -1;
              } while (iVar8 != -1);
            }
          }
          *in_FS_OFFSET = uStack_2c;
          puStack_24 = (undefined1 *)0x87e9c8;
          puStack_28 = (undefined1 *)0x87e9a4;
          FUN_00803b84(piVar7);
          puStack_28 = (undefined1 *)0x87e9ac;
          FUN_00803b84(piVar6);
          return;
        }
        puStack_24 = (undefined1 *)0x87e9c8;
        FUN_00804914("Assertion failure");
      }
      *(undefined1 *)(param_4 + 0x59) = uVar2;
    }
    *(undefined1 *)(param_4 + 0x5a) = uVar1;
  }
  return;
}

