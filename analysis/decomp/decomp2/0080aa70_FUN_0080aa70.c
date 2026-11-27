// 0080aa70 FUN_0080aa70 size=1800

void FUN_0080aa70(byte *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  byte *pbVar4;
  int iVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined1 *extraout_ECX_03;
  undefined1 *extraout_ECX_04;
  undefined1 *extraout_ECX_05;
  undefined1 *extraout_ECX_06;
  undefined1 *puVar6;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 uVar7;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 extraout_EDX_09;
  undefined4 extraout_EDX_10;
  undefined4 extraout_EDX_11;
  undefined4 extraout_EDX_12;
  byte bVar8;
  byte *pbVar9;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar10;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 *local_2c;
  undefined4 *local_28;
  byte local_23;
  char local_22;
  undefined1 local_21;
  ushort local_20;
  ushort local_1e;
  ushort local_1c;
  ushort local_1a;
  undefined1 local_17;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  int local_10;
  byte local_9;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined4 *)0x0;
  local_28 = (undefined4 *)0x0;
  puStack_3c = &LAB_0080b1f1;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = param_1;
  if ((param_1 != (byte *)0x0) && (*(int *)(param_4 + -0x108) < 2)) {
    *(int *)(param_4 + -0x108) = *(int *)(param_4 + -0x108) + 1;
    bVar8 = 0x20;
    local_17 = 0;
    local_21 = 0;
    local_22 = '\0';
    local_8 = param_1;
    while (bVar1 = *local_8, bVar1 != 0) {
      local_9 = bVar1;
      if ((*(byte *)((int)&DAT_008c213c + ((int)(uint)bVar1 >> 3)) >> (bVar1 & 7) & 1) == 0) {
        pbVar4 = (byte *)FUN_0080cf98((LPCSTR)local_8);
        bVar1 = local_9;
        if ((byte)(local_9 + 0x9f) < 0x1a) {
          bVar1 = local_9 - 0x20;
        }
        if ((byte)(bVar1 + 0xbf) < 0x1a) {
          if ((bVar1 == 0x4d) && (bVar8 == 0x48)) {
            bVar1 = 0x4e;
          }
          bVar8 = bVar1;
        }
        local_8 = pbVar4;
        switch(bVar1) {
        case 0x22:
        case 0x27:
          uVar7 = extraout_ECX_00;
          while( true ) {
            bVar1 = *local_8;
            if ((bVar1 == 0) || (bVar1 == local_9)) break;
            if ((*(byte *)((int)&DAT_008c213c + ((int)(uint)bVar1 >> 3)) >> (bVar1 & 7) & 1) == 0) {
              local_8 = local_8 + 1;
            }
            else {
              local_8 = (byte *)FUN_0080cf98((LPCSTR)local_8);
              uVar7 = extraout_ECX_13;
            }
          }
          FUN_0080a6ac((undefined4 *)pbVar4,(int)local_8 - (int)pbVar4,uVar7,param_4);
          if (*local_8 != 0) {
            local_8 = local_8 + 1;
          }
          break;
        default:
          FUN_0080a6ac((undefined4 *)&local_9,1,extraout_ECX_00,param_4);
          break;
        case 0x2f:
          if (DAT_008c5689 != '\0') {
            FUN_0080a6ac((undefined4 *)&DAT_008c5689,1,extraout_ECX_00,param_4);
          }
          break;
        case 0x3a:
          if (DAT_008c5694 != '\0') {
            FUN_0080a6ac((undefined4 *)&DAT_008c5694,1,extraout_ECX_00,param_4);
          }
          break;
        case 0x41:
          FUN_0080a7c0();
          pbVar4 = local_8;
          pbVar9 = local_8 + -1;
          iVar5 = FUN_00809428((char *)pbVar9,"AM/PM",5);
          if (iVar5 == 0) {
            if (0xb < local_1a) {
              pbVar9 = pbVar4 + 2;
            }
            FUN_0080a6ac((undefined4 *)pbVar9,2,extraout_ECX_07,param_4);
            local_22 = '\x01';
            local_8 = local_8 + 4;
          }
          else {
            iVar5 = FUN_00809428((char *)pbVar9,"A/P",3);
            if (iVar5 == 0) {
              if (0xb < local_1a) {
                pbVar9 = pbVar4 + 1;
              }
              FUN_0080a6ac((undefined4 *)pbVar9,1,extraout_ECX_08,param_4);
              local_22 = '\x01';
              local_8 = local_8 + 2;
            }
            else {
              iVar5 = FUN_00809428((char *)pbVar9,"AMPM",4);
              if (iVar5 == 0) {
                if (local_1a < 0xc) {
                  FUN_0080a6f0(DAT_008c5698,extraout_EDX_06,extraout_ECX_09,param_4);
                }
                else {
                  FUN_0080a6f0(DAT_008c569c,extraout_EDX_06,extraout_ECX_09,param_4);
                }
                local_22 = '\x01';
                local_8 = local_8 + 3;
              }
              else {
                iVar5 = FUN_00809428((char *)pbVar9,"AAAA",4);
                if (iVar5 == 0) {
                  puVar6 = (undefined1 *)((int)register0x00000010 + -4);
                  FUN_0080a788();
                  iVar5 = param_4;
                  uVar3 = FUN_0080a5ec(param_4,extraout_EDX_07,puVar6,*(undefined4 *)(param_4 + 8),
                                       *(undefined4 *)(param_4 + 0xc));
                  FUN_0080a6f0(*(undefined4 **)(&DAT_008c5720 + (uVar3 & 0xffff) * 4),
                               extraout_EDX_08,extraout_ECX_10,iVar5);
                  local_8 = local_8 + 3;
                }
                else {
                  iVar5 = FUN_00809428((char *)pbVar9,"AAA",3);
                  if (iVar5 == 0) {
                    puVar6 = (undefined1 *)((int)register0x00000010 + -4);
                    FUN_0080a788();
                    iVar5 = param_4;
                    uVar3 = FUN_0080a5ec(param_4,extraout_EDX_09,puVar6,*(undefined4 *)(param_4 + 8)
                                         ,*(undefined4 *)(param_4 + 0xc));
                    FUN_0080a6f0(*(undefined4 **)(&DAT_008c5704 + (uVar3 & 0xffff) * 4),
                                 extraout_EDX_10,extraout_ECX_12,iVar5);
                    local_8 = local_8 + 2;
                  }
                  else {
                    FUN_0080a6ac((undefined4 *)&local_9,1,extraout_ECX_11,param_4);
                  }
                }
              }
            }
          }
          break;
        case 0x43:
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a75c();
          FUN_0080aa70(DAT_008c568c,extraout_EDX_11,puVar6,param_4);
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a7c0();
          if (((local_1a != 0) || (local_1c != 0)) || (local_1e != 0)) {
            iVar5 = param_4;
            FUN_0080a6ac((undefined4 *)&DAT_0080b220,1,puVar6,param_4);
            FUN_0080aa70(DAT_008c56a4,extraout_EDX_12,iVar5,param_4);
          }
          break;
        case 0x44:
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a75c();
          if (local_10 - 1U < 2) {
            puVar6 = (undefined1 *)((int)register0x00000010 + -4);
            FUN_0080a788();
            FUN_0080a710((uint)local_16,local_10,puVar6,param_4);
          }
          else if (local_10 == 3) {
            iVar5 = param_4;
            uVar3 = FUN_0080a5ec(param_4,extraout_EDX_02,puVar6,*(undefined4 *)(param_4 + 8),
                                 *(undefined4 *)(param_4 + 0xc));
            FUN_0080a6f0(*(undefined4 **)(&DAT_008c5704 + (uVar3 & 0xffff) * 4),extraout_EDX_03,
                         extraout_ECX_01,iVar5);
          }
          else if (local_10 == 4) {
            iVar5 = param_4;
            uVar3 = FUN_0080a5ec(param_4,extraout_EDX_02,puVar6,*(undefined4 *)(param_4 + 8),
                                 *(undefined4 *)(param_4 + 0xc));
            FUN_0080a6f0(*(undefined4 **)(&DAT_008c5720 + (uVar3 & 0xffff) * 4),extraout_EDX_04,
                         extraout_ECX_02,iVar5);
          }
          else if (local_10 == 5) {
            FUN_0080aa70(DAT_008c568c,extraout_EDX_02,puVar6,param_4);
          }
          else {
            FUN_0080aa70(DAT_008c5690,extraout_EDX_02,puVar6,param_4);
          }
          break;
        case 0x45:
          FUN_0080a75c();
          puVar10 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a788();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          iVar5 = param_4;
          FUN_0080a968(local_10,(int *)&local_2c,puVar10,(int)register0x00000010 + -4);
          FUN_0080a6f0(local_2c,extraout_EDX_00,puVar6,iVar5);
          break;
        case 0x47:
          FUN_0080a75c();
          puVar10 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a788();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          iVar5 = param_4;
          FUN_0080a800(local_10,(int *)&local_28,puVar10,(int)register0x00000010 + -4);
          FUN_0080a6f0(local_28,extraout_EDX,puVar6,iVar5);
          break;
        case 0x48:
          FUN_0080a75c();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a7c0();
          local_23 = 0;
          pbVar4 = local_8;
          while (bVar1 = *pbVar4, bVar1 != 0) {
            if ((*(byte *)((int)&DAT_008c213c + ((int)(uint)bVar1 >> 3)) >> (bVar1 & 7) & 1) == 0) {
              bVar1 = *pbVar4;
              if (bVar1 < 0x49) {
                if (bVar1 == 0x48) break;
                if ((bVar1 == 0x22) || (bVar1 == 0x27)) {
                  local_23 = local_23 ^ 1;
                }
                else if (bVar1 == 0x41) goto LAB_0080ade2;
              }
              else if (bVar1 == 0x61) {
LAB_0080ade2:
                if (local_23 == 0) {
                  iVar5 = FUN_00809428((char *)pbVar4,"AM/PM",5);
                  puVar6 = extraout_ECX_04;
                  if (((iVar5 == 0) ||
                      (iVar5 = FUN_00809428((char *)pbVar4,"A/P",3), puVar6 = extraout_ECX_05,
                      iVar5 == 0)) ||
                     (iVar5 = FUN_00809428((char *)pbVar4,"AMPM",4), puVar6 = extraout_ECX_06,
                     iVar5 == 0)) {
                    local_22 = '\x01';
                  }
                  break;
                }
              }
              else if (bVar1 == 0x68) break;
              pbVar4 = pbVar4 + 1;
            }
            else {
              pbVar4 = (byte *)FUN_0080cf98((LPCSTR)pbVar4);
              puVar6 = extraout_ECX_03;
            }
          }
          uVar2 = local_1a;
          if (local_22 != '\0') {
            if (local_1a == 0) {
              uVar2 = 0xc;
            }
            else if (0xc < local_1a) {
              uVar2 = local_1a - 0xc;
            }
          }
          if (2 < local_10) {
            local_10 = 2;
          }
          FUN_0080a710((uint)uVar2,local_10,puVar6,param_4);
          break;
        case 0x4d:
          FUN_0080a75c();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a788();
          if (local_10 - 1U < 2) {
            FUN_0080a710((uint)local_14,local_10,puVar6,param_4);
          }
          else if (local_10 - 1U == 2) {
            FUN_0080a6f0((undefined4 *)(&DAT_008c56a4)[local_14],extraout_EDX_01,puVar6,param_4);
          }
          else {
            FUN_0080a6f0(*(undefined4 **)(&DAT_008c56d4 + (uint)local_14 * 4),extraout_EDX_01,puVar6
                         ,param_4);
          }
          break;
        case 0x4e:
          FUN_0080a75c();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a7c0();
          if (2 < local_10) {
            local_10 = 2;
          }
          FUN_0080a710((uint)local_1c,local_10,puVar6,param_4);
          break;
        case 0x53:
          FUN_0080a75c();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a7c0();
          if (2 < local_10) {
            local_10 = 2;
          }
          FUN_0080a710((uint)local_1e,local_10,puVar6,param_4);
          break;
        case 0x54:
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a75c();
          if (local_10 == 1) {
            FUN_0080aa70(DAT_008c56a0,extraout_EDX_05,puVar6,param_4);
          }
          else {
            FUN_0080aa70(DAT_008c56a4,extraout_EDX_05,puVar6,param_4);
          }
          break;
        case 0x59:
          FUN_0080a75c();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a788();
          if (local_10 < 3) {
            FUN_0080a710((uint)local_12 % 100,2,100,param_4);
          }
          else {
            FUN_0080a710((uint)local_12,4,puVar6,param_4);
          }
          break;
        case 0x5a:
          FUN_0080a75c();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0080a7c0();
          if (3 < local_10) {
            local_10 = 3;
          }
          FUN_0080a710((uint)local_20,local_10,puVar6,param_4);
        }
      }
      else {
        iVar5 = param_4;
        uVar3 = FUN_0080cf78((LPCSTR)local_8);
        FUN_0080a6ac((undefined4 *)local_8,uVar3,extraout_ECX,iVar5);
        local_8 = (byte *)FUN_0080cf98((LPCSTR)local_8);
        bVar8 = 0x20;
      }
    }
    *(int *)(param_4 + -0x108) = *(int *)(param_4 + -0x108) + -1;
  }
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_0080b1f8;
  puStack_3c = (undefined1 *)0x80b1f0;
  FUN_00804958((int *)&local_2c,2);
  return;
}

