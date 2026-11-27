// 008a2b20 FUN_008a2b20 size=5361

void FUN_008a2b20(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int extraout_ECX;
  int iVar8;
  int extraout_ECX_00;
  int extraout_ECX_01;
  int extraout_ECX_02;
  int extraout_ECX_03;
  int extraout_ECX_04;
  int extraout_ECX_05;
  int extraout_ECX_06;
  int extraout_ECX_07;
  int extraout_ECX_08;
  int extraout_ECX_09;
  int extraout_ECX_10;
  int extraout_ECX_11;
  int extraout_ECX_12;
  int extraout_ECX_13;
  int extraout_ECX_14;
  int extraout_ECX_15;
  int extraout_ECX_16;
  int extraout_ECX_17;
  int extraout_ECX_18;
  int extraout_ECX_19;
  int extraout_ECX_20;
  int extraout_ECX_21;
  int extraout_ECX_22;
  int extraout_ECX_23;
  int extraout_ECX_24;
  int extraout_ECX_25;
  int extraout_ECX_26;
  int extraout_ECX_27;
  int extraout_ECX_28;
  int extraout_ECX_29;
  int extraout_ECX_30;
  int extraout_ECX_31;
  int extraout_ECX_32;
  int extraout_ECX_33;
  int extraout_ECX_34;
  int extraout_ECX_35;
  int extraout_ECX_36;
  int extraout_ECX_37;
  int extraout_ECX_38;
  int extraout_ECX_39;
  int extraout_ECX_40;
  int extraout_ECX_41;
  int extraout_ECX_42;
  int extraout_ECX_43;
  int extraout_ECX_44;
  int extraout_ECX_45;
  int extraout_ECX_46;
  int extraout_ECX_47;
  int extraout_ECX_48;
  int extraout_ECX_49;
  int extraout_ECX_50;
  int extraout_ECX_51;
  int extraout_ECX_52;
  int extraout_ECX_53;
  int extraout_ECX_54;
  int extraout_ECX_55;
  int extraout_ECX_56;
  int extraout_ECX_57;
  int extraout_ECX_58;
  int extraout_ECX_59;
  int extraout_ECX_60;
  int extraout_ECX_61;
  byte *extraout_EDX;
  byte *pbVar9;
  undefined4 *in_FS_OFFSET;
  uint *puVar10;
  char *pcVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined1 uVar15;
  undefined4 uVar16;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  uint *local_124;
  uint *local_120;
  uint *local_11c;
  uint *local_118;
  uint *local_114;
  uint *local_110;
  uint *local_10c;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_128 = local_108 + 0x104;
  local_124 = (uint *)0x0;
  local_120 = (uint *)0x0;
  local_11c = (uint *)0x0;
  local_118 = (uint *)0x0;
  local_114 = (uint *)0x0;
  local_110 = (uint *)0x0;
  local_10c = (uint *)0x0;
  puStack_12c = &LAB_008a4362;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  FUN_0086cdb8(*(int **)(DAT_009054ac + 0x44),1,param_3,0x42d40000);
  FUN_0089496c(DAT_009054b0);
  FUN_008949d8(DAT_009054b0,0x23e,0x1c6,1,0x9999999a,0x3ff19999,1,(uint *)&DAT_008a4378,1);
  FUN_008949d8(DAT_009054b0,7,0x4e,1,0,0x3ff00000,0,(uint *)"player",0);
  FUN_008949d8(DAT_009054b0,0x54,0x4e,1,0x9999999a,0x3ff19999,0,(uint *)&DAT_008a4398,1);
  FUN_008949d8(DAT_009054b0,0x9e,0x4e,1,0x9999999a,0x3ff19999,1,(uint *)"active",99);
  FUN_008949d8(DAT_009054b0,0x100,0x4e,1,0x9999999a,0x3ff19999,0,(uint *)&DAT_008a43b8,1);
  FUN_008949d8(DAT_009054b0,0x149,0x4e,1,0x9999999a,0x3ff19999,0,(uint *)"right",1);
  FUN_008949d8(DAT_009054b0,0x192,0x4e,1,0x9999999a,0x3ff19999,0,(uint *)&DAT_008a43d8,1);
  FUN_008949d8(DAT_009054b0,0x1dc,0x4e,1,0x9999999a,0x3ff19999,1,(uint *)&DAT_008a43e8,199);
  local_8 = 0;
  do {
    pbVar9 = local_108;
    uVar3 = local_8 + 1;
    if (SCARRY4(local_8,1)) {
      uVar3 = thunk_FUN_00802898(uVar3);
      pbVar9 = extraout_EDX;
    }
    FUN_00803598(uVar3,(char *)pbVar9);
    FUN_00804b98((int *)(param_4 + -4),local_108);
    uVar16 = 0;
    puVar4 = *(uint **)(param_4 + -4);
    uVar15 = 0;
    uVar14 = 0x3ff00000;
    uVar13 = 0;
    uVar12 = 1;
    iVar7 = (int)((longlong)(int)local_8 * 0x10);
    puVar10 = puVar4;
    if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
      uVar15 = 0;
      puVar4 = (uint *)thunk_FUN_00802898((uint)puVar4);
      iVar7 = extraout_ECX;
    }
    iVar8 = iVar7 + 0x52;
    if (SCARRY4(iVar7,0x52)) {
      puVar4 = (uint *)thunk_FUN_00802898((uint)puVar4);
      iVar8 = extraout_ECX_00;
    }
    iVar7 = iVar8 + 3;
    if (SCARRY4(iVar8,3)) {
      puVar4 = (uint *)thunk_FUN_00802898((uint)puVar4);
      iVar7 = extraout_ECX_01;
    }
    iVar8 = iVar7 + 0x10;
    if (SCARRY4(iVar7,0x10)) {
      thunk_FUN_00802898((uint)puVar4);
      iVar8 = extraout_ECX_02;
    }
    FUN_008949d8(DAT_009054b0,0x1a,iVar8,uVar12,uVar13,uVar14,uVar15,puVar10,uVar16);
    uVar3 = local_8;
    if (0xb < local_8) {
      uVar3 = thunk_FUN_00802898(local_8);
    }
    uVar5 = (uint)((longlong)(int)uVar3 * 3);
    if ((longlong)(int)uVar5 != (longlong)(int)uVar3 * 3) {
      uVar5 = thunk_FUN_00802898(uVar5);
    }
    FUN_00803598((uint)(byte)(&DAT_009084d7)[uVar5 * 4],(char *)local_108);
    FUN_00804b98((int *)(param_4 + -4),local_108);
    uVar3 = local_8 + 2000;
    if (SCARRY4(local_8,2000)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    FUN_00804c40((int *)&local_10c,*(undefined4 **)(param_4 + -4),(undefined4 *)&DAT_008a43f4);
    uVar15 = 1;
    uVar14 = 0x3ff00000;
    uVar13 = 0;
    uVar12 = 1;
    iVar7 = (int)((longlong)(int)local_8 * 0x10);
    puVar4 = local_10c;
    puVar10 = local_10c;
    if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
      uVar15 = 1;
      puVar4 = (uint *)thunk_FUN_00802898((uint)local_10c);
      iVar7 = extraout_ECX_03;
    }
    iVar8 = iVar7 + 0x52;
    if (SCARRY4(iVar7,0x52)) {
      puVar4 = (uint *)thunk_FUN_00802898((uint)puVar4);
      iVar8 = extraout_ECX_04;
    }
    iVar7 = iVar8 + 0x10;
    if (SCARRY4(iVar8,0x10)) {
      thunk_FUN_00802898((uint)puVar4);
      iVar7 = extraout_ECX_05;
    }
    FUN_008949d8(DAT_009054b0,0x54,iVar7,uVar12,uVar13,uVar14,uVar15,puVar10,uVar3);
    uVar3 = local_8;
    if (0xb < local_8) {
      uVar3 = thunk_FUN_00802898(local_8);
    }
    uVar5 = (uint)((longlong)(int)uVar3 * 3);
    if ((longlong)(int)uVar5 != (longlong)(int)uVar3 * 3) {
      uVar5 = thunk_FUN_00802898(uVar5);
    }
    cVar1 = (&DAT_009084cc)[uVar5 * 4];
    if (cVar1 == '\x01') {
      uVar3 = local_8 + 100;
      if (SCARRY4(local_8,100)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      puVar4 = (uint *)&DAT_008a4400;
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_06;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_07;
      }
      FUN_008949d8(DAT_009054b0,0x9e,iVar8,uVar12,uVar13,uVar14,uVar15,puVar4,uVar5);
    }
    else if (cVar1 == '\x02') {
      uVar3 = local_8 + 100;
      if (SCARRY4(local_8,100)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pcVar11 = "human";
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_08;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_09;
      }
      FUN_008949d8(DAT_009054b0,0x9e,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
    }
    else if (cVar1 == '\x03') {
      uVar3 = local_8 + 100;
      if (SCARRY4(local_8,100)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pcVar11 = "cpuiq0";
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_10;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_11;
      }
      FUN_008949d8(DAT_009054b0,0x9e,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
    }
    else if (cVar1 == '\x04') {
      uVar3 = local_8 + 100;
      if (SCARRY4(local_8,100)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pcVar11 = "cpuiq10";
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_12;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_13;
      }
      FUN_008949d8(DAT_009054b0,0x9e,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
    }
    local_8 = local_8 + 1;
  } while (local_8 != 0xc);
  FUN_008949d8(DAT_009054b0,7,100,1,0xcccccccd,0x3feccccc,0,(uint *)"c00ff00",1);
  FUN_008949d8(DAT_009054b0,7,0x74,1,0xcccccccd,0x3feccccc,0,(uint *)"cff0000",1);
  FUN_008949d8(DAT_009054b0,7,0x84,1,0xcccccccd,0x3feccccc,0,(uint *)"c0000ff",1);
  FUN_008949d8(DAT_009054b0,7,0x94,1,0xcccccccd,0x3feccccc,0,(uint *)"c00ffff",1);
  FUN_008949d8(DAT_009054b0,7,0xa4,1,0xcccccccd,0x3feccccc,0,(uint *)"cffff00",1);
  FUN_008949d8(DAT_009054b0,7,0xb4,1,0xcccccccd,0x3feccccc,0,(uint *)"cff00ff",1);
  FUN_008949d8(DAT_009054b0,7,0xc4,1,0xcccccccd,0x3feccccc,0,(uint *)"c00ff80",1);
  FUN_008949d8(DAT_009054b0,7,0xd4,1,0xcccccccd,0x3feccccc,0,(uint *)"c0080ff",1);
  FUN_008949d8(DAT_009054b0,7,0xe4,1,0xcccccccd,0x3feccccc,0,(uint *)"c808080",1);
  FUN_008949d8(DAT_009054b0,7,0xf4,1,0xcccccccd,0x3feccccc,0,(uint *)"cff8000",1);
  FUN_008949d8(DAT_009054b0,7,0x104,1,0xcccccccd,0x3feccccc,0,(uint *)"cff0080",1);
  FUN_008949d8(DAT_009054b0,7,0x114,1,0xcccccccd,0x3feccccc,0,(uint *)"c8000ff",1);
  local_8 = 0;
  do {
    uVar3 = local_8 + 300;
    if (SCARRY4(local_8,300)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    uVar5 = local_8;
    if (0xb < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
    }
    uVar6 = (uint)((longlong)(int)uVar5 * 3);
    if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 3) {
      uVar6 = thunk_FUN_00802898(uVar6);
    }
    FUN_0089f3e8((uint)(byte)(&DAT_009084d4)[uVar6 * 4],(int *)&local_110);
    uVar15 = 1;
    uVar14 = 0x3ff00000;
    uVar13 = 0;
    uVar12 = 1;
    iVar7 = (int)((longlong)(int)local_8 * 0x10);
    puVar4 = local_110;
    puVar10 = local_110;
    if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
      uVar15 = 1;
      puVar4 = (uint *)thunk_FUN_00802898((uint)local_110);
      iVar7 = extraout_ECX_14;
    }
    iVar8 = iVar7 + 0x62;
    if (SCARRY4(iVar7,0x62)) {
      thunk_FUN_00802898((uint)puVar4);
      iVar8 = extraout_ECX_15;
    }
    FUN_008949d8(DAT_009054b0,0x100,iVar8,uVar12,uVar13,uVar14,uVar15,puVar10,uVar3);
    uVar3 = local_8 + 400;
    if (SCARRY4(local_8,400)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    uVar5 = local_8;
    if (0xb < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
    }
    uVar6 = (uint)((longlong)(int)uVar5 * 3);
    if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 3) {
      uVar6 = thunk_FUN_00802898(uVar6);
    }
    FUN_0089f3e8((uint)(byte)(&DAT_009084d5)[uVar6 * 4],(int *)&local_114);
    uVar15 = 1;
    uVar14 = 0x3ff00000;
    uVar13 = 0;
    uVar12 = 1;
    iVar7 = (int)((longlong)(int)local_8 * 0x10);
    puVar4 = local_114;
    puVar10 = local_114;
    if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
      uVar15 = 1;
      puVar4 = (uint *)thunk_FUN_00802898((uint)local_114);
      iVar7 = extraout_ECX_16;
    }
    iVar8 = iVar7 + 0x62;
    if (SCARRY4(iVar7,0x62)) {
      thunk_FUN_00802898((uint)puVar4);
      iVar8 = extraout_ECX_17;
    }
    FUN_008949d8(DAT_009054b0,0x149,iVar8,uVar12,uVar13,uVar14,uVar15,puVar10,uVar3);
    uVar3 = local_8 + 500;
    if (SCARRY4(local_8,500)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    uVar5 = local_8;
    if (0xb < local_8) {
      uVar5 = thunk_FUN_00802898(local_8);
    }
    uVar6 = (uint)((longlong)(int)uVar5 * 3);
    if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 3) {
      uVar6 = thunk_FUN_00802898(uVar6);
    }
    FUN_0089f3e8((uint)(byte)(&DAT_009084d6)[uVar6 * 4],(int *)&local_118);
    uVar15 = 1;
    uVar14 = 0x3ff00000;
    uVar13 = 0;
    uVar12 = 1;
    iVar7 = (int)((longlong)(int)local_8 * 0x10);
    puVar4 = local_118;
    puVar10 = local_118;
    if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
      uVar15 = 1;
      puVar4 = (uint *)thunk_FUN_00802898((uint)local_118);
      iVar7 = extraout_ECX_18;
    }
    iVar8 = iVar7 + 0x62;
    if (SCARRY4(iVar7,0x62)) {
      thunk_FUN_00802898((uint)puVar4);
      iVar8 = extraout_ECX_19;
    }
    FUN_008949d8(DAT_009054b0,0x192,iVar8,uVar12,uVar13,uVar14,uVar15,puVar10,uVar3);
    local_8 = local_8 + 1;
  } while (local_8 != 0xc);
  local_8 = 0;
  do {
    uVar3 = local_8;
    if (0xb < local_8) {
      uVar3 = thunk_FUN_00802898(local_8);
    }
    uVar5 = (uint)((longlong)(int)uVar3 * 3);
    if ((longlong)(int)uVar5 != (longlong)(int)uVar3 * 3) {
      uVar5 = thunk_FUN_00802898(uVar5);
    }
    bVar2 = (&DAT_009084cd)[uVar5 * 4];
    if (bVar2 < 0xc) {
      if (bVar2 == 0xb) {
        uVar3 = local_8 + 200;
        if (SCARRY4(local_8,200)) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        pcVar11 = "rocket_launcher";
        uVar15 = 1;
        uVar14 = 0x3ff00000;
        uVar13 = 0;
        uVar12 = 1;
        iVar7 = (int)((longlong)(int)local_8 * 0x10);
        uVar5 = uVar3;
        if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
          uVar15 = 1;
          uVar3 = thunk_FUN_00802898(uVar3);
          iVar7 = extraout_ECX_40;
        }
        iVar8 = iVar7 + 0x62;
        if (SCARRY4(iVar7,0x62)) {
          thunk_FUN_00802898(uVar3);
          iVar8 = extraout_ECX_41;
        }
        FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
      }
      else {
        switch(bVar2) {
        case 1:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "traveller";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_20;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_21;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 2:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "speeder";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_22;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_23;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 3:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "stopper";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_24;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_25;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 4:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "warper";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_26;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_27;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 5:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "reverser";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_28;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_29;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 6:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "killer";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_30;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_31;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 7:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "laser_shooter";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_32;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_33;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 8:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "multiplier";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_34;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_35;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 9:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "virus_infester";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_36;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_37;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 10:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "repeller";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_38;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_39;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
        }
      }
    }
    else if (bVar2 < 0x12) {
      if (bVar2 == 0x11) {
        uVar3 = local_8 + 200;
        if (SCARRY4(local_8,200)) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        pcVar11 = "w_infernal";
        uVar15 = 1;
        uVar14 = 0x3ff00000;
        uVar13 = 0;
        uVar12 = 1;
        iVar7 = (int)((longlong)(int)local_8 * 0x10);
        uVar5 = uVar3;
        if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
          uVar15 = 1;
          uVar3 = thunk_FUN_00802898(uVar3);
          iVar7 = extraout_ECX_52;
        }
        iVar8 = iVar7 + 0x62;
        if (SCARRY4(iVar7,0x62)) {
          thunk_FUN_00802898(uVar3);
          iVar8 = extraout_ECX_53;
        }
        FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
      }
      else {
        switch(bVar2) {
        case 0xc:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "atomic_bomber";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_42;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_43;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 0xd:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "reproducer";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_44;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_45;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 0xe:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "erector";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_46;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_47;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 0xf:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "teleporter";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_48;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_49;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
          break;
        case 0x10:
          uVar3 = local_8 + 200;
          if (SCARRY4(local_8,200)) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          pcVar11 = "shooter";
          uVar15 = 1;
          uVar14 = 0x3ff00000;
          uVar13 = 0;
          uVar12 = 1;
          iVar7 = (int)((longlong)(int)local_8 * 0x10);
          uVar5 = uVar3;
          if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
            uVar15 = 1;
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar7 = extraout_ECX_50;
          }
          iVar8 = iVar7 + 0x62;
          if (SCARRY4(iVar7,0x62)) {
            thunk_FUN_00802898(uVar3);
            iVar8 = extraout_ECX_51;
          }
          FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
        }
      }
    }
    else if (bVar2 == 0x12) {
      uVar3 = local_8 + 200;
      if (SCARRY4(local_8,200)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pcVar11 = "w_thicker";
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_54;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_55;
      }
      FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
    }
    else if (bVar2 == 0x13) {
      uVar3 = local_8 + 200;
      if (SCARRY4(local_8,200)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pcVar11 = "pauser";
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_56;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_57;
      }
      FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
    }
    else if (bVar2 == 0x14) {
      uVar3 = local_8 + 200;
      if (SCARRY4(local_8,200)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pcVar11 = "virus_controller";
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_58;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_59;
      }
      FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
    }
    else if (bVar2 == 0xff) {
      uVar3 = local_8 + 200;
      if (SCARRY4(local_8,200)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      pcVar11 = "w_random";
      uVar15 = 1;
      uVar14 = 0x3ff00000;
      uVar13 = 0;
      uVar12 = 1;
      iVar7 = (int)((longlong)(int)local_8 * 0x10);
      uVar5 = uVar3;
      if ((longlong)iVar7 != (longlong)(int)local_8 * 0x10) {
        uVar15 = 1;
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar7 = extraout_ECX_60;
      }
      iVar8 = iVar7 + 0x62;
      if (SCARRY4(iVar7,0x62)) {
        thunk_FUN_00802898(uVar3);
        iVar8 = extraout_ECX_61;
      }
      FUN_008949d8(DAT_009054b0,0x1dc,iVar8,uVar12,uVar13,uVar14,uVar15,(uint *)pcVar11,uVar5);
    }
    local_8 = local_8 + 1;
  } while (local_8 != 0xc);
  FUN_008949d8(DAT_009054b0,0x1a,0x12e,1,0x9999999a,0x3ff19999,0,(uint *)"bonus",1);
  if (DAT_0090855c == '\0') {
    FUN_008949d8(DAT_009054b0,100,0x12e,1,0,0x3ff00000,1,(uint *)&DAT_008a4400,700);
  }
  else {
    FUN_008949d8(DAT_009054b0,100,0x12e,1,0,0x3ff00000,1,(uint *)&DAT_008a46ac,700);
  }
  FUN_008949d8(DAT_009054b0,0x1a,0x146,1,0x9999999a,0x3ff19999,0,(uint *)"speed",1);
  if (DAT_0090855d == '\0') {
    FUN_008949d8(DAT_009054b0,100,0x147,1,0,0x3ff00000,1,(uint *)"accelerating",800);
    FUN_008949d8(DAT_009054b0,0xf0,0x147,1,0,0x3ff00000,0,(uint *)&DAT_008a46f4,1);
    FUN_008949d8(DAT_009054b0,400,0x147,1,0,0x3ff00000,0,(uint *)&DAT_008a4704,1);
    uVar12 = 0x514;
    FUN_008a29b8((uint)DAT_00908566,(int *)&local_120);
    FUN_008949d8(DAT_009054b0,0x140,0x149,1,0,0x3ff00000,1,local_120,uVar12);
    uVar12 = 0x578;
    FUN_008a29b8((uint)DAT_00908567,(int *)&local_124);
    FUN_008949d8(DAT_009054b0,0x1c0,0x149,1,0,0x3ff00000,1,local_124,uVar12);
  }
  else {
    FUN_008949d8(DAT_009054b0,100,0x147,1,0,0x3ff00000,1,(uint *)"constant",800);
    uVar12 = 0x4b0;
    FUN_008a29b8((uint)DAT_00908565,(int *)&local_11c);
    FUN_008949d8(DAT_009054b0,0xde,0x149,1,0,0x3ff00000,1,local_11c,uVar12);
  }
  FUN_008949d8(DAT_009054b0,0x1a,0x15e,1,0x9999999a,0x3ff19999,0,(uint *)"starting_position",1);
  switch(DAT_0090855e) {
  case 0:
    FUN_008949d8(DAT_009054b0,0xde,0x15f,1,0,0x3ff00000,1,(uint *)"into_the_middle",900);
    break;
  case 1:
    FUN_008949d8(DAT_009054b0,0xde,0x15f,1,0,0x3ff00000,1,(uint *)"away_from_the_middle",900);
    break;
  case 2:
    FUN_008949d8(DAT_009054b0,0xde,0x15f,1,0,0x3ff00000,1,(uint *)"circle",900);
    break;
  case 3:
    FUN_008949d8(DAT_009054b0,0xde,0x15f,1,0,0x3ff00000,1,(uint *)"proportional_random",900);
    break;
  case 4:
    FUN_008949d8(DAT_009054b0,0xde,0x15f,1,0,0x3ff00000,1,(uint *)"random",900);
    break;
  case 5:
    FUN_008949d8(DAT_009054b0,0xde,0x15f,1,0,0x3ff00000,1,(uint *)&DAT_008a47a0,900);
  }
  FUN_008949d8(DAT_009054b0,0x1a,0x176,1,0x9999999a,0x3ff19999,0,(uint *)"score_limit",1);
  switch(DAT_00908564) {
  case 0:
    FUN_008949d8(DAT_009054b0,200,0x179,1,0,0x3ff00000,1,(uint *)&DAT_008a47c4,0x44c);
    break;
  case 1:
    FUN_008949d8(DAT_009054b0,200,0x179,1,0,0x3ff00000,1,(uint *)&DAT_008a47d0,0x44c);
    break;
  case 2:
    FUN_008949d8(DAT_009054b0,200,0x179,1,0,0x3ff00000,1,(uint *)&DAT_008a47dc,0x44c);
    break;
  case 3:
    FUN_008949d8(DAT_009054b0,200,0x179,1,0,0x3ff00000,1,(uint *)&DAT_008a47e8,0x44c);
    break;
  case 4:
    FUN_008949d8(DAT_009054b0,200,0x179,1,0,0x3ff00000,1,(uint *)&DAT_008a47f4,0x44c);
    break;
  case 5:
    FUN_008949d8(DAT_009054b0,200,0x179,1,0,0x3ff00000,1,(uint *)"1000b",0x44c);
  }
  FUN_008949d8(DAT_009054b0,0x1a,0x1ae,1,0x9999999a,0x3ff19999,0,(uint *)"background_effect",1);
  if (DAT_00908569 == '\0') {
    FUN_008949d8(DAT_009054b0,0xe6,0x1af,1,0,0x3ff00000,1,(uint *)&DAT_008a4400,0x3ee);
  }
  else {
    FUN_008949d8(DAT_009054b0,0xe6,0x1af,1,0,0x3ff00000,1,(uint *)&DAT_008a46ac,0x3ee);
  }
  FUN_008949d8(DAT_009054b0,0x1a,0x1c6,1,0x9999999a,0x3ff19999,0,(uint *)"sounds",1);
  if (DAT_00908568 == '\0') {
    FUN_008949d8(DAT_009054b0,0x72,0x1c7,1,0,0x3ff00000,1,(uint *)&DAT_008a4400,0x3ed);
  }
  else {
    FUN_008949d8(DAT_009054b0,0x72,0x1c7,1,0,0x3ff00000,1,(uint *)&DAT_008a46ac,0x3ed);
  }
  FUN_008949d8(DAT_009054b0,0x13a,0x1c6,1,0x9999999a,0x3ff19999,0,(uint *)"music",1);
  if (DAT_0090856b == '\0') {
    FUN_008949d8(DAT_009054b0,0x183,0x1c7,1,0,0x3ff00000,1,(uint *)&DAT_008a4400,0x3ef);
  }
  else {
    FUN_008949d8(DAT_009054b0,0x183,0x1c7,1,0,0x3ff00000,1,(uint *)&DAT_008a46ac,0x3ef);
  }
  FUN_008949d8(DAT_009054b0,0xaa,0x1c6,1,0x9999999a,0x3ff19999,0,(uint *)"speech",1);
  if (DAT_0090856a == '\0') {
    FUN_008949d8(DAT_009054b0,0x100,0x1c7,1,0,0x3ff00000,1,(uint *)&DAT_008a4400,0x3f0);
  }
  else {
    FUN_008949d8(DAT_009054b0,0x100,0x1c7,1,0,0x3ff00000,1,(uint *)&DAT_008a46ac,0x3f0);
  }
  if (DAT_0090856c == '\0') {
    FUN_008949d8(DAT_009054b0,0x1c2,0x1b7,1,0x9999999a,0x3ff19999,1,(uint *)"leftright",0x3f1);
  }
  else {
    FUN_008949d8(DAT_009054b0,0x1c2,0x1b7,1,0x9999999a,0x3ff19999,1,(uint *)"rightleft",0x3f1);
  }
  FUN_008949d8(DAT_009054b0,0x154,0x176,1,0x9999999a,0x3ff19999,0,(uint *)"game_number",1);
  if (DAT_0090855f == '\0') {
    FUN_008949d8(DAT_009054b0,0x208,0x177,1,0,0x3ff00000,1,(uint *)&DAT_008a48ac,1000);
  }
  else {
    FUN_008949d8(DAT_009054b0,0x208,0x177,1,0,0x3ff00000,1,(uint *)&DAT_008a489c,1000);
  }
  FUN_008949d8(DAT_009054b0,0x1a,0x186,1,0x9999999a,0x3ff19999,0,(uint *)"game_time",1);
  if (DAT_00908560 == '\0') {
    FUN_008949d8(DAT_009054b0,200,0x187,1,0,0x3ff00000,1,(uint *)&DAT_008a48ac,0x3e9);
  }
  else {
    FUN_008949d8(DAT_009054b0,200,0x187,1,0,0x3ff00000,1,(uint *)&DAT_008a489c,0x3e9);
  }
  FUN_008949d8(DAT_009054b0,0x154,0x186,1,0x9999999a,0x3ff19999,0,(uint *)"real_time",1);
  if (DAT_00908561 == '\0') {
    FUN_008949d8(DAT_009054b0,0x208,0x187,1,0,0x3ff00000,1,(uint *)&DAT_008a48ac,0x3ea);
  }
  else {
    FUN_008949d8(DAT_009054b0,0x208,0x187,1,0,0x3ff00000,1,(uint *)&DAT_008a489c,0x3ea);
  }
  FUN_008949d8(DAT_009054b0,0x1a,0x196,1,0x9999999a,0x3ff19999,0,(uint *)"score",1);
  if (DAT_00908562 == '\0') {
    FUN_008949d8(DAT_009054b0,200,0x197,1,0,0x3ff00000,1,(uint *)&DAT_008a48ac,0x3eb);
  }
  else {
    FUN_008949d8(DAT_009054b0,200,0x197,1,0,0x3ff00000,1,(uint *)&DAT_008a489c,0x3eb);
  }
  FUN_008949d8(DAT_009054b0,0x154,0x196,1,0x9999999a,0x3ff19999,0,(uint *)"positions",1);
  if (DAT_00908563 == '\0') {
    uVar12 = 1;
    FUN_008949d8(DAT_009054b0,0x208,0x197,1,0,0x3ff00000,1,(uint *)"surprise",0x3ec);
  }
  else {
    uVar12 = 1;
    FUN_008949d8(DAT_009054b0,0x208,0x197,1,0,0x3ff00000,1,(uint *)&DAT_008a489c,0x3ec);
  }
  *in_FS_OFFSET = uVar12;
  FUN_00804958((int *)&local_124,7);
  return;
}

