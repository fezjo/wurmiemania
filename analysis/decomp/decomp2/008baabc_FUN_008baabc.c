// 008baabc FUN_008baabc size=3397

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008baabc(void)

{
  byte *pbVar1;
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
  undefined4 extraout_ECX_27;
  undefined4 extraout_ECX_28;
  undefined4 extraout_ECX_29;
  undefined4 extraout_ECX_30;
  undefined4 extraout_ECX_31;
  undefined4 extraout_ECX_32;
  undefined4 extraout_ECX_33;
  undefined4 extraout_ECX_34;
  undefined4 extraout_ECX_35;
  undefined4 extraout_ECX_36;
  undefined4 extraout_ECX_37;
  undefined4 extraout_ECX_38;
  undefined4 extraout_ECX_39;
  undefined4 extraout_ECX_40;
  undefined4 extraout_ECX_41;
  undefined4 extraout_ECX_42;
  undefined4 extraout_ECX_43;
  undefined4 extraout_ECX_44;
  undefined4 extraout_ECX_45;
  undefined4 extraout_ECX_46;
  undefined4 extraout_ECX_47;
  undefined4 extraout_ECX_48;
  undefined4 extraout_ECX_49;
  undefined4 extraout_ECX_50;
  undefined4 extraout_ECX_51;
  undefined4 extraout_ECX_52;
  undefined4 extraout_ECX_53;
  undefined4 extraout_ECX_54;
  undefined4 extraout_ECX_55;
  undefined4 extraout_ECX_56;
  undefined4 extraout_ECX_57;
  undefined4 extraout_ECX_58;
  undefined4 extraout_ECX_59;
  undefined4 extraout_ECX_60;
  undefined4 extraout_ECX_61;
  undefined4 extraout_ECX_62;
  undefined4 extraout_ECX_63;
  undefined4 extraout_ECX_64;
  undefined4 extraout_ECX_65;
  undefined4 extraout_ECX_66;
  undefined4 extraout_ECX_67;
  undefined4 extraout_ECX_68;
  undefined4 extraout_ECX_69;
  undefined4 extraout_ECX_70;
  undefined4 extraout_ECX_71;
  undefined4 extraout_ECX_72;
  undefined4 extraout_ECX_73;
  undefined4 extraout_ECX_74;
  undefined4 extraout_ECX_75;
  undefined4 extraout_ECX_76;
  undefined4 extraout_ECX_77;
  undefined4 extraout_ECX_78;
  undefined4 extraout_ECX_79;
  undefined4 extraout_ECX_80;
  undefined4 extraout_ECX_81;
  undefined4 extraout_ECX_82;
  undefined4 extraout_ECX_83;
  undefined4 extraout_ECX_84;
  undefined4 extraout_ECX_85;
  undefined4 extraout_ECX_86;
  undefined4 extraout_ECX_87;
  undefined4 extraout_ECX_88;
  undefined4 extraout_ECX_89;
  undefined4 extraout_ECX_90;
  undefined4 extraout_ECX_91;
  undefined4 extraout_ECX_92;
  undefined4 extraout_ECX_93;
  undefined4 extraout_ECX_94;
  undefined4 extraout_ECX_95;
  undefined4 extraout_ECX_96;
  undefined4 extraout_ECX_97;
  undefined4 extraout_ECX_98;
  undefined4 uVar5;
  uint *extraout_EDX;
  uint *puVar6;
  uint extraout_EDX_00;
  int extraout_EDX_01;
  uint extraout_EDX_02;
  int extraout_EDX_03;
  undefined4 *in_FS_OFFSET;
  float fVar7;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  uint local_120;
  byte local_11c [256];
  uint *local_1c;
  int local_18;
  uint local_14;
  uint local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_124 = local_11c + 0x118;
  local_1c = (uint *)0x0;
  local_8 = (uint *)0x0;
  puStack_128 = &LAB_008bb801;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  if (DAT_00908562 != '\0') {
    pbVar1 = local_11c + 0x118;
    if (DAT_0092cf94 == 0) {
      iVar2 = FUN_008b9bd4();
      uVar3 = iVar2 - 1;
      if (SBORROW4(iVar2,1)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pbVar1 = puStack_124;
      if (-1 < (int)uVar3) {
        local_18 = uVar3 + 1;
        local_10 = 0;
        do {
          uVar3 = FUN_008b9ca0(local_10);
          FUN_008bbe18(uVar3,(int *)&local_1c);
          uVar3 = local_10;
          puVar6 = local_1c;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
            puVar6 = extraout_EDX;
          }
          FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfa8 + uVar3 * 4) + 0x90),puVar6);
          local_10 = local_10 + 1;
          local_18 = local_18 + -1;
          pbVar1 = puStack_124;
        } while (local_18 != 0);
      }
    }
    puStack_124 = pbVar1;
    if (DAT_0092cf94 == 0) {
      iVar2 = FUN_008b9bd4();
      uVar3 = iVar2 - 1;
      if (SBORROW4(iVar2,1)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      if (-1 < (int)uVar3) {
        local_18 = uVar3 + 1;
        local_10 = 0;
        do {
          local_14 = 1;
          do {
            uVar3 = local_14;
            if (3 < local_14) {
              uVar3 = thunk_FUN_00802898(local_14);
            }
            uVar4 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar4 = extraout_EDX_00;
            }
            iVar2 = (int)((longlong)(int)uVar4 * 2);
            if ((longlong)iVar2 != (longlong)(int)uVar4 * 2) {
              uVar3 = thunk_FUN_00802898(uVar3);
              iVar2 = extraout_EDX_01;
            }
            (**(code **)(**(int **)(&DAT_0092cfd8 + uVar3 * 4 + iVar2 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfd8 + uVar3 * 4 + iVar2 * 8),0);
            local_14 = local_14 + 1;
          } while (local_14 != 4);
          uVar3 = FUN_008b9ca0(local_10);
          if (0xb < uVar3) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          local_c = *(int *)(&DAT_0092cf64 + uVar3 * 4);
          FUN_00803598(local_c % 10,(char *)local_11c);
          FUN_00804b98(&local_8,local_11c);
          uVar3 = local_10;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
          }
          uVar4 = (uint)((longlong)(int)uVar3 * 2);
          if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
            uVar4 = thunk_FUN_00802898(uVar4);
          }
          FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x90),local_8);
          uVar3 = (uint)((longlong)(int)local_10 * 0x25);
          uVar5 = extraout_ECX;
          if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x25) {
            uVar3 = thunk_FUN_00802898(uVar3);
            uVar5 = extraout_ECX_00;
          }
          uVar4 = uVar3 + 0xc3;
          if (SCARRY4(uVar3,0xc3)) {
            uVar4 = thunk_FUN_00802898(uVar4);
            uVar5 = extraout_ECX_01;
          }
          fVar7 = (float)(int)uVar4;
          uVar3 = local_10;
          local_120 = uVar4;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
            uVar5 = extraout_ECX_02;
          }
          uVar4 = (uint)((longlong)(int)uVar3 * 2);
          if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
            uVar4 = thunk_FUN_00802898(uVar4);
            uVar5 = extraout_ECX_03;
          }
          FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
          uVar3 = local_10;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
          }
          uVar4 = (uint)((longlong)(int)uVar3 * 2);
          if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
            uVar4 = thunk_FUN_00802898(uVar4);
          }
          (**(code **)(**(int **)(&DAT_0092cfd8 + uVar4 * 8) + 0x3c))
                    (*(int **)(&DAT_0092cfd8 + uVar4 * 8),1);
          if (9 < local_c) {
            FUN_00803598((local_c / 10) % 10,(char *)local_11c);
            FUN_00804b98(&local_8,local_11c);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x90),local_8);
            uVar3 = (uint)((longlong)(int)local_10 * 0x25);
            uVar5 = extraout_ECX_04;
            if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x25) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar5 = extraout_ECX_05;
            }
            uVar4 = uVar3 + 0xc3;
            if (SCARRY4(uVar3,0xc3)) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_06;
            }
            fVar7 = (float)(int)uVar4;
            uVar3 = local_10;
            local_120 = uVar4;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_07;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_08;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_09;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_10;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_11;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_12;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_13;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            (**(code **)(**(int **)(&DAT_0092cfdc + uVar4 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfdc + uVar4 * 8),1);
          }
          if (99 < local_c) {
            FUN_00803598((local_c / 100) % 10,(char *)local_11c);
            FUN_00804b98(&local_8,local_11c);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x90),local_8);
            uVar3 = (uint)((longlong)(int)local_10 * 0x25);
            uVar5 = extraout_ECX_14;
            if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x25) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar5 = extraout_ECX_15;
            }
            uVar4 = uVar3 + 0xc3;
            if (SCARRY4(uVar3,0xc3)) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_16;
            }
            fVar7 = (float)(int)uVar4;
            uVar3 = local_10;
            local_120 = uVar4;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_17;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_18;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_19;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_20;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_21;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_22;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_23;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_24;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_25;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_26;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_27;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_28;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            (**(code **)(**(int **)(&DAT_0092cfe0 + uVar4 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfe0 + uVar4 * 8),1);
          }
          if (999 < local_c) {
            FUN_00803598((local_c / 1000) % 10,(char *)local_11c);
            FUN_00804b98(&local_8,local_11c);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfe4 + uVar4 * 8) + 0x90),local_8);
            uVar3 = (uint)((longlong)(int)local_10 * 0x25);
            uVar5 = extraout_ECX_29;
            if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x25) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar5 = extraout_ECX_30;
            }
            uVar4 = uVar3 + 0xc3;
            if (SCARRY4(uVar3,0xc3)) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_31;
            }
            fVar7 = (float)(int)uVar4;
            uVar3 = local_10;
            local_120 = uVar4;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_32;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_33;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfe4 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_34;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_35;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_36;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_37;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_38;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_39;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_40;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_41;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_42;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_43;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_44;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_45;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_46;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_47;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_48;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            (**(code **)(**(int **)(&DAT_0092cfe4 + uVar4 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfe4 + uVar4 * 8),1);
          }
          local_10 = local_10 + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
    }
    if (DAT_0092cf94 == 1) {
      iVar2 = FUN_008b9e20();
      uVar3 = iVar2 - 1;
      if (SBORROW4(iVar2,1)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      if (-1 < (int)uVar3) {
        local_18 = uVar3 + 1;
        local_10 = 0;
        do {
          uVar3 = FUN_008b9fd8(local_10);
          uVar4 = uVar3 + 1;
          if (SCARRY4(uVar3,1)) {
            uVar4 = thunk_FUN_00802898(uVar4);
          }
          FUN_00803598(uVar4,(char *)local_11c);
          FUN_00804b98(&local_8,local_11c);
          uVar3 = local_10;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
          }
          FUN_0087783c(*(int *)(*(int *)(&DAT_0092d098 + uVar3 * 4) + 0x90),local_8);
          local_10 = local_10 + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
    }
    if (DAT_0092cf94 == 1) {
      iVar2 = FUN_008b9e20();
      uVar3 = iVar2 - 1;
      if (SBORROW4(iVar2,1)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      if (-1 < (int)uVar3) {
        local_18 = uVar3 + 1;
        local_10 = 0;
        do {
          local_14 = 1;
          do {
            uVar3 = local_14;
            if (3 < local_14) {
              uVar3 = thunk_FUN_00802898(local_14);
            }
            uVar4 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar4 = extraout_EDX_02;
            }
            iVar2 = (int)((longlong)(int)uVar4 * 2);
            if ((longlong)iVar2 != (longlong)(int)uVar4 * 2) {
              uVar3 = thunk_FUN_00802898(uVar3);
              iVar2 = extraout_EDX_03;
            }
            (**(code **)(**(int **)(&DAT_0092cfd8 + uVar3 * 4 + iVar2 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfd8 + uVar3 * 4 + iVar2 * 8),0);
            local_14 = local_14 + 1;
          } while (local_14 != 4);
          uVar3 = FUN_008b9fd8(local_10);
          if (3 < uVar3) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          local_c = *(int *)(&DAT_0092cf98 + uVar3 * 4);
          FUN_00803598(local_c % 10,(char *)local_11c);
          FUN_00804b98(&local_8,local_11c);
          uVar3 = local_10;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
          }
          uVar4 = (uint)((longlong)(int)uVar3 * 2);
          if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
            uVar4 = thunk_FUN_00802898(uVar4);
          }
          FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x90),local_8);
          uVar3 = (uint)((longlong)(int)local_10 * 0x57);
          uVar5 = extraout_ECX_49;
          if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x57) {
            uVar3 = thunk_FUN_00802898(uVar3);
            uVar5 = extraout_ECX_50;
          }
          uVar4 = uVar3 + 0xc6;
          if (SCARRY4(uVar3,0xc6)) {
            uVar4 = thunk_FUN_00802898(uVar4);
            uVar5 = extraout_ECX_51;
          }
          fVar7 = (float)(int)uVar4;
          uVar3 = local_10;
          local_120 = uVar4;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
            uVar5 = extraout_ECX_52;
          }
          uVar4 = (uint)((longlong)(int)uVar3 * 2);
          if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
            uVar4 = thunk_FUN_00802898(uVar4);
            uVar5 = extraout_ECX_53;
          }
          FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
          uVar3 = local_10;
          if (0xb < local_10) {
            uVar3 = thunk_FUN_00802898(local_10);
          }
          uVar4 = (uint)((longlong)(int)uVar3 * 2);
          if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
            uVar4 = thunk_FUN_00802898(uVar4);
          }
          (**(code **)(**(int **)(&DAT_0092cfd8 + uVar4 * 8) + 0x3c))
                    (*(int **)(&DAT_0092cfd8 + uVar4 * 8),1);
          if (9 < local_c) {
            FUN_00803598((local_c / 10) % 10,(char *)local_11c);
            FUN_00804b98(&local_8,local_11c);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x90),local_8);
            uVar3 = (uint)((longlong)(int)local_10 * 0x57);
            uVar5 = extraout_ECX_54;
            if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x57) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar5 = extraout_ECX_55;
            }
            uVar4 = uVar3 + 0xc6;
            if (SCARRY4(uVar3,0xc6)) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_56;
            }
            fVar7 = (float)(int)uVar4;
            uVar3 = local_10;
            local_120 = uVar4;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_57;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_58;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_59;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_60;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_61;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_62;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_63;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            (**(code **)(**(int **)(&DAT_0092cfdc + uVar4 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfdc + uVar4 * 8),1);
          }
          if (99 < local_c) {
            FUN_00803598((local_c / 100) % 10,(char *)local_11c);
            FUN_00804b98(&local_8,local_11c);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x90),local_8);
            uVar3 = (uint)((longlong)(int)local_10 * 0x57);
            uVar5 = extraout_ECX_64;
            if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x57) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar5 = extraout_ECX_65;
            }
            uVar4 = uVar3 + 0xc6;
            if (SCARRY4(uVar3,0xc6)) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_66;
            }
            fVar7 = (float)(int)uVar4;
            uVar3 = local_10;
            local_120 = uVar4;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_67;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_68;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_69;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_70;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_71;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_72;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_73;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_74;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_75;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_76;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_77;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_78;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            (**(code **)(**(int **)(&DAT_0092cfe0 + uVar4 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfe0 + uVar4 * 8),1);
          }
          if (999 < local_c) {
            FUN_00803598((local_c / 1000) % 10,(char *)local_11c);
            FUN_00804b98(&local_8,local_11c);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            FUN_0087783c(*(int *)(*(int *)(&DAT_0092cfe4 + uVar4 * 8) + 0x90),local_8);
            uVar3 = (uint)((longlong)(int)local_10 * 0x57);
            uVar5 = extraout_ECX_79;
            if ((longlong)(int)uVar3 != (longlong)(int)local_10 * 0x57) {
              uVar3 = thunk_FUN_00802898(uVar3);
              uVar5 = extraout_ECX_80;
            }
            uVar4 = uVar3 + 0xc6;
            if (SCARRY4(uVar3,0xc6)) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_81;
            }
            fVar7 = (float)(int)uVar4;
            uVar3 = local_10;
            local_120 = uVar4;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_82;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_83;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfe4 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_84;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_85;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_86;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_87;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_88;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfd8 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_89;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_90;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_91;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_92;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_93;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfdc + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            uVar5 = extraout_ECX_94;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_95;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_96;
            }
            fVar7 = *(float *)(*(int *)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x44) + 0x18) +
                    _DAT_008bb80c;
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
              uVar5 = extraout_ECX_97;
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
              uVar5 = extraout_ECX_98;
            }
            FUN_0086cdb8(*(int **)(*(int *)(&DAT_0092cfe0 + uVar4 * 8) + 0x44),0,uVar5,(int)fVar7);
            uVar3 = local_10;
            if (0xb < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            uVar4 = (uint)((longlong)(int)uVar3 * 2);
            if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
              uVar4 = thunk_FUN_00802898(uVar4);
            }
            (**(code **)(**(int **)(&DAT_0092cfe4 + uVar4 * 8) + 0x3c))
                      (*(int **)(&DAT_0092cfe4 + uVar4 * 8),1);
          }
          local_10 = local_10 + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
    }
  }
  *in_FS_OFFSET = uStack_12c;
  puStack_124 = &LAB_008bb808;
  puStack_128 = (undefined1 *)0x8bb7f8;
  FUN_00804934((int *)&local_1c);
  puStack_128 = (undefined1 *)0x8bb800;
  FUN_00804934(&local_8);
  return;
}

