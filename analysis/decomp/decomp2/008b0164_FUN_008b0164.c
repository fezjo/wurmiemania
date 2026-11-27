// 008b0164 FUN_008b0164 size=6261

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008b0164(void)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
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
  undefined4 uVar7;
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
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  byte *extraout_EDX_02;
  byte *extraout_EDX_03;
  byte *pbVar8;
  uint extraout_EDX_04;
  int extraout_EDX_05;
  uint extraout_EDX_06;
  int extraout_EDX_07;
  int *in_FS_OFFSET;
  bool bVar9;
  undefined *local_37c;
  uint *local_378;
  uint *local_374;
  int local_370;
  undefined *local_36c;
  uint *local_368;
  int local_364;
  undefined *local_360;
  uint *local_35c;
  int local_358;
  uint local_354;
  undefined *local_350;
  uint *local_34c;
  int local_348;
  uint *local_344;
  int local_340;
  byte local_33c [256];
  RECT local_23c;
  undefined4 local_22c [82];
  undefined4 uStackY_e4;
  char cVar10;
  uint *puVar11;
  uint *puVar12;
  RECT *pRVar13;
  int local_18;
  undefined1 *local_14;
  uint *local_10;
  int *local_c;
  int *local_8;
  
  local_10 = (uint *)((int)register0x00000010 + -4);
  iVar6 = 0x6f;
  do {
    local_8 = (int *)0x0;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_14 = &LAB_008b1a0d;
  local_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_18;
  local_8 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',0);
  local_c = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX);
  (**(code **)(*local_c + 0x40))(local_c,0x20);
  (**(code **)(*local_c + 0x34))(local_c,0x20);
  iVar6 = FUN_0082a298(local_c,extraout_EDX,extraout_ECX_00);
  FUN_00825614(*(int **)(iVar6 + 0x14),0);
  FUN_00817c74(0,0,0x20,&local_23c.left,0x20);
  pRVar13 = &local_23c;
  piVar1 = (int *)FUN_0082a298(local_c,extraout_EDX_00,extraout_ECX_01);
  FUN_008259b8(piVar1,pRVar13);
  FUN_00817c74(0,0,0x20,&local_23c.left,0x20);
  pRVar13 = &local_23c;
  piVar1 = (int *)FUN_0082a298(local_c,extraout_EDX_01,extraout_ECX_02);
  FUN_008259b8(piVar1,pRVar13);
  FUN_008799ac(*(int *)(DAT_008c87b4 + 0x314),(uint *)"empty",local_c);
  FUN_008bf6e8();
  FUN_00879894(*(int *)(DAT_008c87b4 + 0x318),(uint *)&DAT_008b1a44,(uint *)"logo.bmp",'\x01');
  FUN_00809120("logo.bmp");
  FUN_008bf6e8();
  puVar11 = (uint *)0x1;
  FUN_00879894(*(int *)(DAT_008c87b4 + 0x31c),(uint *)"mania",(uint *)"wurmiemania.bmp",'\x01');
  FUN_00809120("wurmiemania.bmp");
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x314) + 0x34));
  if (0 < iVar6) {
    iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x314) + 0x34));
    uVar2 = iVar6 - 1;
    if (SBORROW4(iVar6,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      local_14 = (undefined1 *)0x0;
      do {
        iVar6 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x314) + 0x34),(int)local_14);
        FUN_0087418c(*(int **)(*(int *)(*(int *)(iVar6 + 0x18) + 0x18) + 0x1c),3,extraout_ECX_03,1.0
                    );
        FUN_00877770((int *)0x8b031a,'\x01');
        piVar1 = (int *)FUN_008777a4(0x8b031a);
        FUN_00875f0c(piVar1,'\x02');
        piVar1 = (int *)FUN_008777a4(0x8b031a);
        FUN_00875fb4(piVar1,'\x01');
        FUN_0087418c(*(int **)(iRam008b0332 + 0x24),2,extraout_ECX_04,1.0);
        FUN_0087418c(*(int **)(iRam008b0372 + 0x24),0,extraout_ECX_05,1.0);
        FUN_0087418c(*(int **)(iRam008b0387 + 0x24),1,extraout_ECX_06,1.0);
        FUN_0087418c(*(int **)(iRam008b039f + 0x24),3,extraout_ECX_07,1.0);
        piVar1 = (int *)FUN_008777a4(0x8b039f);
        iVar6 = 0x8b03ae;
        FUN_008760cc(piVar1,'\x03');
        local_14 = local_14 + 1;
      } while (iVar6 != 1);
    }
  }
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x318) + 0x34));
  if (0 < iVar6) {
    iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x318) + 0x34));
    uVar2 = iVar6 - 1;
    if (SBORROW4(iVar6,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      local_14 = (undefined1 *)0x0;
      do {
        iVar6 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x318) + 0x34),(int)local_14);
        piVar1 = *(int **)(iVar6 + 0x18);
        FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_08,1.0);
        FUN_00877770(piVar1,'\x01');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875f0c(piVar3,'\x02');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875fb4(piVar3,'\x01');
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_09,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_10,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_11,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_12,1.0);
        piVar1 = (int *)FUN_008777a4((int)piVar1);
        iVar6 = 0x8b04cd;
        FUN_008760cc(piVar1,'\x03');
        local_14 = local_14 + 1;
      } while (iVar6 != 1);
    }
  }
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x31c) + 0x34));
  if (0 < iVar6) {
    iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x31c) + 0x34));
    uVar2 = iVar6 - 1;
    if (SBORROW4(iVar6,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      local_14 = (undefined1 *)0x0;
      do {
        iVar6 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x31c) + 0x34),(int)local_14);
        piVar1 = *(int **)(iVar6 + 0x18);
        FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_13,1.0);
        FUN_00877770(piVar1,'\x01');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875f0c(piVar3,'\x02');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875fb4(piVar3,'\x01');
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_14,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_15,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_16,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_17,1.0);
        piVar1 = (int *)FUN_008777a4((int)piVar1);
        iVar6 = 0x8b05ec;
        FUN_008760cc(piVar1,'\x01');
        local_14 = local_14 + 1;
      } while (iVar6 != 1);
    }
  }
  FUN_008b0074((uint *)&DAT_008b1a8c,(uint *)"rip.bmp");
  FUN_008b0074((uint *)&DAT_008b1aac,(uint *)"shot.bmp");
  FUN_008b0074((uint *)"fire_ball",(uint *)"fire_ball.bmp");
  FUN_008b0074((uint *)"tripple",(uint *)"tripple.bmp");
  FUN_008b0074((uint *)"laserv",(uint *)"laserv.bmp");
  FUN_008b0074((uint *)"laserh",(uint *)"laserh.bmp");
  local_14 = (undefined1 *)0x1;
  do {
    local_18 = 1;
    puVar12 = puVar11;
    do {
      FUN_00803598((uint)local_14,(char *)local_33c);
      FUN_00804b98((int *)((int)register0x00000010 + -0x1c),local_33c);
      switch(local_18) {
      case 1:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1b54);
        break;
      case 2:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1b60);
        break;
      case 3:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1b6c);
        break;
      case 4:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1b78);
        break;
      case 5:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1b84);
        break;
      case 6:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1b90);
        break;
      case 7:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1b9c);
        break;
      case 8:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1ba8);
        break;
      case 9:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1bb4);
        break;
      case 10:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1bc0);
        break;
      case 0xb:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1bcc);
        break;
      case 0xc:
        FUN_008049cc((int *)((int)register0x00000010 + -0x20),0x8b1bd8);
      }
      FUN_00804cb4(&local_340,4);
      puVar11 = puVar12;
      FUN_00804cb4((int *)&local_344,3);
      FUN_008b0074(local_344,puVar12);
      local_18 = local_18 + 1;
      puVar12 = puVar11;
    } while (local_18 != 0xd);
    local_14 = (undefined1 *)((int)local_14 + 1);
  } while (local_14 != (undefined1 *)0xa);
  FUN_008b0074((uint *)"rocket1",(uint *)"rocket1.bmp");
  FUN_008b0074((uint *)"rocket2",(uint *)"rocket2.bmp");
  FUN_008b0074((uint *)"rocket3",(uint *)"rocket3.bmp");
  FUN_008b0074((uint *)"target",(uint *)"target.bmp");
  FUN_008b0074((uint *)"digger1",(uint *)"digger1.bmp");
  FUN_008b0074((uint *)"digger2",(uint *)"digger2.bmp");
  FUN_008b0074((uint *)"digger3",(uint *)"digger3.bmp");
  FUN_008b0074((uint *)"s_bomb_1",(uint *)"s_bomb_1.bmp");
  FUN_008b0074((uint *)"s_bomb_2",(uint *)"s_bomb_2.bmp");
  FUN_008b0074((uint *)"s_bomb_3",(uint *)"s_bomb_3.bmp");
  FUN_008b0074((uint *)"x_bomb_1",(uint *)"x_bomb_1.bmp");
  FUN_008b0074((uint *)"x_bomb_2",(uint *)"x_bomb_2.bmp");
  FUN_008b0074((uint *)"x_bomb_3",(uint *)"x_bomb_3.bmp");
  FUN_008b0074((uint *)"x_bomb_4",(uint *)"x_bomb_4.bmp");
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 800) + 0x34));
  if (0 < iVar6) {
    iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 800) + 0x34));
    uVar2 = iVar6 - 1;
    if (SBORROW4(iVar6,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      iVar6 = uVar2 + 1;
      local_14 = (undefined1 *)0x0;
      do {
        iVar4 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 800) + 0x34),(int)local_14);
        piVar1 = *(int **)(iVar4 + 0x18);
        FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_18,1.0);
        FUN_00877770(piVar1,'\x01');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875f0c(piVar3,'\x02');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875fb4(piVar3,'\x01');
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_19,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_20,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_21,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_22,1.0);
        piVar1 = (int *)FUN_008777a4((int)piVar1);
        FUN_008760cc(piVar1,'\x01');
        local_14 = (undefined1 *)((int)local_14 + 1);
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  iVar6 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 800) + 0x34),0);
  piVar1 = *(int **)(iVar6 + 0x18);
  FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_23,0.6);
  FUN_00877770(piVar1,'\x01');
  piVar3 = (int *)FUN_008777a4((int)piVar1);
  FUN_00875f0c(piVar3,'\x02');
  piVar3 = (int *)FUN_008777a4((int)piVar1);
  FUN_00875fb4(piVar3,'\x01');
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_24,1.0);
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_25,1.0);
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_26,1.0);
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_27,1.0);
  piVar1 = (int *)FUN_008777a4((int)piVar1);
  FUN_008760cc(piVar1,'\x01');
  local_14 = (undefined1 *)0x1;
  do {
    iVar6 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 800) + 0x34),(int)local_14);
    piVar1 = *(int **)(iVar6 + 0x18);
    FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_28,1.0);
    FUN_00877770(piVar1,'\x02');
    piVar3 = (int *)FUN_008777a4((int)piVar1);
    FUN_00875f0c(piVar3,'\x02');
    piVar3 = (int *)FUN_008777a4((int)piVar1);
    FUN_00875fb4(piVar3,'\x01');
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_29,1.0);
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_30,1.0);
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_31,1.0);
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_32,1.0);
    piVar1 = (int *)FUN_008777a4((int)piVar1);
    FUN_008760cc(piVar1,'\x01');
    local_14 = (undefined1 *)((int)local_14 + 1);
  } while (local_14 != (undefined1 *)0x4);
  local_14 = (undefined1 *)0x1;
  do {
    pbVar8 = local_33c;
    uVar2 = (uint)((longlong)(int)local_14 * 2);
    if ((longlong)(int)uVar2 != (longlong)(int)local_14 * 2) {
      uVar2 = thunk_FUN_00802898(uVar2);
      pbVar8 = extraout_EDX_02;
    }
    uVar5 = uVar2 - 1;
    if (SBORROW4(uVar2,1)) {
      uVar5 = thunk_FUN_00802898(uVar5);
      pbVar8 = extraout_EDX_03;
    }
    FUN_00803598(uVar5,(char *)pbVar8);
    FUN_00804b98((int *)&local_10,local_33c);
    iVar6 = FUN_00804bf4((int)local_10);
    if (iVar6 < 2) {
      FUN_00804c40((int *)&local_10,(undefined4 *)&DAT_008b1e34,local_10);
    }
    FUN_00804cb4(&local_348,3);
    FUN_008bf6e8();
    cVar10 = -0xc;
    FUN_00804cb4((int *)&local_34c,3);
    FUN_00879894(*(int *)(DAT_008c87b4 + 0x324),local_10,local_34c,cVar10);
    FUN_00804cb4((int *)&local_350,3);
    FUN_00809120(local_350);
    local_14 = (undefined1 *)((int)local_14 + 1);
  } while (local_14 != (undefined1 *)0x33);
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x324) + 0x34));
  if (0 < iVar6) {
    iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x324) + 0x34));
    uVar2 = iVar6 - 1;
    if (SBORROW4(iVar6,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      iVar6 = uVar2 + 1;
      local_14 = (undefined1 *)0x0;
      do {
        iVar4 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x324) + 0x34),(int)local_14);
        piVar1 = *(int **)(iVar4 + 0x18);
        if ((int)local_14 < 0x28) {
          FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_33,1.0);
        }
        else {
          uVar2 = 0x31 - (int)local_14;
          uVar7 = extraout_ECX_33;
          if (SBORROW4(0x31,(int)local_14)) {
            uVar2 = thunk_FUN_00802898(uVar2);
            uVar7 = extraout_ECX_34;
          }
          local_354 = uVar2;
          FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,uVar7,(float)(int)uVar2 / _DAT_008b1e48);
        }
        FUN_00877770(piVar1,'\x01');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875f0c(piVar3,'\x04');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875fb4(piVar3,'\x01');
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_35,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_36,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_37,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_38,1.0);
        piVar1 = (int *)FUN_008777a4((int)piVar1);
        FUN_008760cc(piVar1,'\x03');
        local_14 = (undefined1 *)((int)local_14 + 1);
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  local_14 = (undefined1 *)0x0;
  do {
    FUN_00803598((uint)local_14,(char *)local_33c);
    FUN_00804b98((int *)&local_10,local_33c);
    iVar6 = FUN_00804bf4((int)local_10);
    if (iVar6 < 3) {
      do {
        FUN_00804c40((int *)&local_10,(undefined4 *)&DAT_008b1e34,local_10);
        iVar6 = FUN_00804bf4((int)local_10);
      } while (iVar6 != 3);
    }
    FUN_00804cb4(&local_358,3);
    FUN_008bf6e8();
    cVar10 = -0xc;
    FUN_00804cb4((int *)&local_35c,3);
    FUN_00879894(*(int *)(DAT_008c87b4 + 0x328),local_10,local_35c,cVar10);
    FUN_00804cb4((int *)&local_360,3);
    FUN_00809120(local_360);
    local_14 = (undefined1 *)((int)local_14 + 1);
  } while (local_14 != (undefined1 *)0x19);
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x328) + 0x34));
  if (0 < iVar6) {
    iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x328) + 0x34));
    uVar2 = iVar6 - 1;
    if (SBORROW4(iVar6,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      iVar6 = uVar2 + 1;
      local_14 = (undefined1 *)0x0;
      do {
        iVar4 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x328) + 0x34),(int)local_14);
        piVar1 = *(int **)(iVar4 + 0x18);
        FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_39,1.0);
        FUN_00877770(piVar1,'\x01');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875f0c(piVar3,'\x04');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875fb4(piVar3,'\x01');
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_40,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_41,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_42,1.0);
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_43,1.0);
        piVar1 = (int *)FUN_008777a4((int)piVar1);
        FUN_008760cc(piVar1,'\x03');
        local_14 = (undefined1 *)((int)local_14 + 1);
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  local_14 = (undefined1 *)0x0;
  do {
    FUN_00803598((uint)local_14,(char *)local_33c);
    FUN_00804b98((int *)&local_10,local_33c);
    iVar6 = FUN_00804bf4((int)local_10);
    if (iVar6 < 2) {
      FUN_00804c40((int *)&local_10,(undefined4 *)&DAT_008b1e34,local_10);
    }
    FUN_00804cb4(&local_364,3);
    FUN_008bf6e8();
    cVar10 = -0xc;
    FUN_00804cb4((int *)&local_368,3);
    FUN_00879894(*(int *)(DAT_008c87b4 + 0x330),local_10,local_368,cVar10);
    FUN_00804cb4((int *)&local_36c,3);
    FUN_00809120(local_36c);
    local_14 = (undefined1 *)((int)local_14 + 1);
  } while (local_14 != (undefined1 *)0x30);
  FUN_008b00ec((uint *)"bomb1",(uint *)"bomb1.bmp");
  FUN_008b00ec((uint *)"bomb2",(uint *)"bomb2.bmp");
  FUN_008b00ec((uint *)"bomb3",(uint *)"bomb3.bmp");
  FUN_008b00ec((uint *)"cherry1",(uint *)"cherry1.bmp");
  FUN_008b00ec((uint *)"cherry2",(uint *)"cherry2.bmp");
  FUN_008b00ec((uint *)"fire1",(uint *)"fire1.bmp");
  FUN_008b00ec((uint *)"fire2",(uint *)"fire2.bmp");
  FUN_008b00ec((uint *)"fire3",(uint *)"fire3.bmp");
  FUN_008b00ec((uint *)"heart1",(uint *)"heart1.bmp");
  FUN_008b00ec((uint *)"heart2",(uint *)"heart2.bmp");
  FUN_008b00ec((uint *)"poison1",(uint *)"poison1.bmp");
  FUN_008b00ec((uint *)"poison2",(uint *)"poison2.bmp");
  FUN_008b00ec((uint *)"b_up_1",(uint *)"b_up_1.bmp");
  FUN_008b00ec((uint *)"b_up_2",(uint *)"b_up_2.bmp");
  FUN_008b00ec((uint *)"b_down_1",(uint *)"b_down_1.bmp");
  FUN_008b00ec((uint *)"b_down_2",(uint *)"b_down_2.bmp");
  FUN_008b00ec((uint *)"b_digger_1",(uint *)"b_digger_1.bmp");
  FUN_008b00ec((uint *)"b_digger_2",(uint *)"b_digger_2.bmp");
  FUN_008b00ec((uint *)"b_digger_3",(uint *)"b_digger_3.bmp");
  FUN_008b00ec((uint *)"b_xonix_1",(uint *)"b_xonix_1.bmp");
  FUN_008b00ec((uint *)"b_xonix_2",(uint *)"b_xonix_2.bmp");
  FUN_008b00ec((uint *)"b_xonix_3",(uint *)"b_xonix_3.bmp");
  FUN_008b00ec((uint *)"b_xonix_4",(uint *)"b_xonix_4.bmp");
  FUN_008b00ec((uint *)"b_no_rocket_1",(uint *)"b_no_rocket_1.bmp");
  FUN_008b00ec((uint *)"b_no_rocket_2",(uint *)"b_no_rocket_2.bmp");
  FUN_008b00ec((uint *)"b_no_rocket_3",(uint *)"b_no_rocket_3.bmp");
  FUN_008b00ec((uint *)"b_no_virus_1",(uint *)"b_no_virus_1.bmp");
  FUN_008b00ec((uint *)"b_no_virus_2",(uint *)"b_no_virus_2.bmp");
  FUN_008b00ec((uint *)"b_no_virus_3",(uint *)"b_no_virus_3.bmp");
  local_14 = (undefined1 *)0x0;
  do {
    iVar6 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x330) + 0x34),(int)local_14);
    piVar1 = *(int **)(iVar6 + 0x18);
    FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_44,1.0);
    FUN_00877770(piVar1,'\x01');
    piVar3 = (int *)FUN_008777a4((int)piVar1);
    FUN_00875f0c(piVar3,'\x04');
    piVar3 = (int *)FUN_008777a4((int)piVar1);
    FUN_00875fb4(piVar3,'\x01');
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_45,1.0);
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_46,1.0);
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_47,1.0);
    FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_48,1.0);
    piVar1 = (int *)FUN_008777a4((int)piVar1);
    FUN_008760cc(piVar1,'\x03');
    local_14 = (undefined1 *)((int)local_14 + 1);
  } while (local_14 != (undefined1 *)0x30);
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x330) + 0x34));
  uVar2 = iVar6 - 1;
  if (SBORROW4(iVar6,1)) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  if (0x2f < (int)uVar2) {
    iVar6 = uVar2 - 0x2f;
    local_14 = (undefined1 *)0x30;
    do {
      iVar4 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x330) + 0x34),(int)local_14);
      piVar1 = *(int **)(iVar4 + 0x18);
      FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_49,1.0);
      FUN_00877770(piVar1,'\x01');
      piVar3 = (int *)FUN_008777a4((int)piVar1);
      FUN_00875f0c(piVar3,'\x05');
      piVar3 = (int *)FUN_008777a4((int)piVar1);
      FUN_00875fb4(piVar3,'\x01');
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_50,1.0);
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_51,1.0);
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_52,1.0);
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_53,1.0);
      piVar1 = (int *)FUN_008777a4((int)piVar1);
      FUN_008760cc(piVar1,'\x01');
      local_14 = (undefined1 *)((int)local_14 + 1);
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  local_14 = (undefined1 *)0x0;
  do {
    FUN_00803598((uint)local_14,(char *)local_33c);
    FUN_00804b98((int *)&local_10,local_33c);
    iVar6 = FUN_00804bf4((int)local_10);
    if (iVar6 < 2) {
      FUN_00804c40((int *)&local_10,(undefined4 *)&DAT_008b1e34,local_10);
    }
    FUN_00804cb4(&local_370,3);
    FUN_008bf6e8();
    cVar10 = -0xc;
    FUN_00804cb4((int *)&local_374,3);
    puVar11 = local_374;
    FUN_00804c40((int *)&local_378,(undefined4 *)&DAT_008b2330,local_10);
    FUN_00879894(*(int *)(DAT_008c87b4 + 0x334),local_378,puVar11,cVar10);
    FUN_00804cb4((int *)&local_37c,3);
    FUN_00809120(local_37c);
    local_14 = (undefined1 *)((int)local_14 + 1);
  } while (local_14 != (undefined1 *)0x18);
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x334) + 0x34));
  uVar2 = iVar6 - 1;
  if (SBORROW4(iVar6,1)) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  if (-1 < (int)uVar2) {
    iVar6 = uVar2 + 1;
    local_14 = (undefined1 *)0x0;
    do {
      iVar4 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x334) + 0x34),(int)local_14);
      piVar1 = *(int **)(iVar4 + 0x18);
      uStackY_e4 = 0x8b15da;
      FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_54,1.0);
      FUN_00877770(piVar1,'\x01');
      piVar3 = (int *)FUN_008777a4((int)piVar1);
      FUN_00875f0c(piVar3,'\x04');
      piVar3 = (int *)FUN_008777a4((int)piVar1);
      FUN_00875fb4(piVar3,'\x01');
      uStackY_e4 = 0x8b161a;
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_55,1.0);
      uStackY_e4 = 0x8b162f;
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_56,1.0);
      uStackY_e4 = 0x8b1647;
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_57,1.0);
      uStackY_e4 = 0x8b165f;
      FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_58,1.0);
      piVar1 = (int *)FUN_008777a4((int)piVar1);
      FUN_008760cc(piVar1,'\x01');
      local_14 = (undefined1 *)((int)local_14 + 1);
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  FUN_008bf900("menu_items.dat",(undefined4 *)"dat.pak");
  FUN_00802e5c(local_22c,"menu_items.dat");
  FUN_00802bf8((undefined *)local_22c);
  FUN_008028a4();
  DAT_009054c8 = 0;
  FUN_0080334c((undefined *)local_22c,(int *)&local_10);
  FUN_008033b8((undefined *)local_22c);
  FUN_008028a4();
  while (local_10 != (uint *)0x0) {
    uVar2 = DAT_009054c8;
    if (0x3ff < DAT_009054c8) {
      uVar2 = thunk_FUN_00802898(DAT_009054c8);
    }
    uVar5 = (uint)((longlong)(int)uVar2 * 3);
    if ((longlong)(int)uVar5 != (longlong)(int)uVar2 * 3) {
      uVar5 = thunk_FUN_00802898(uVar5);
    }
    FUN_00804988(&DAT_009054cc + uVar5,local_10);
    uVar5 = FUN_00803268((undefined *)local_22c);
    uVar2 = DAT_009054c8;
    if (0x3ff < DAT_009054c8) {
      uVar5 = thunk_FUN_00802898(uVar5);
      uVar2 = extraout_EDX_04;
    }
    iVar6 = (int)((longlong)(int)uVar2 * 3);
    if ((longlong)iVar6 != (longlong)(int)uVar2 * 3) {
      uVar5 = thunk_FUN_00802898(uVar5);
      iVar6 = extraout_EDX_05;
    }
    (&DAT_009054d0)[iVar6] = uVar5;
    FUN_008033b8((undefined *)local_22c);
    FUN_008028a4();
    uVar5 = FUN_00803268((undefined *)local_22c);
    uVar2 = DAT_009054c8;
    if (0x3ff < DAT_009054c8) {
      uVar5 = thunk_FUN_00802898(uVar5);
      uVar2 = extraout_EDX_06;
    }
    iVar6 = (int)((longlong)(int)uVar2 * 3);
    if ((longlong)iVar6 != (longlong)(int)uVar2 * 3) {
      uVar5 = thunk_FUN_00802898(uVar5);
      iVar6 = extraout_EDX_07;
    }
    (&DAT_009054d4)[iVar6] = uVar5;
    FUN_008033b8((undefined *)local_22c);
    uVar2 = FUN_008028a4();
    bVar9 = SCARRY4(DAT_009054c8,1);
    DAT_009054c8 = DAT_009054c8 + 1;
    if (bVar9) {
      thunk_FUN_00802898(uVar2);
    }
    FUN_0080334c((undefined *)local_22c,(int *)&local_10);
    FUN_008033b8((undefined *)local_22c);
    FUN_008028a4();
  }
  FUN_00802ff4((undefined *)local_22c);
  FUN_008028a4();
  FUN_00809120("menu_items.dat");
  FUN_008c0050();
  iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x32c) + 0x34));
  if (0 < iVar6) {
    iVar6 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x32c) + 0x34));
    uVar2 = iVar6 - 1;
    if (SBORROW4(iVar6,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      iVar6 = uVar2 + 1;
      local_14 = (undefined1 *)0x0;
      do {
        iVar4 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x32c) + 0x34),(int)local_14);
        piVar1 = *(int **)(iVar4 + 0x18);
        uStackY_e4 = 0x8b184f;
        FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_59,1.0);
        FUN_00877770(piVar1,'\x01');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875f0c(piVar3,'\0');
        piVar3 = (int *)FUN_008777a4((int)piVar1);
        FUN_00875fb4(piVar3,'\x01');
        uStackY_e4 = 0x8b188f;
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_60,1.0);
        uStackY_e4 = 0x8b18a4;
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_61,1.0);
        uStackY_e4 = 0x8b18bc;
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_62,1.0);
        uStackY_e4 = 0x8b18d4;
        FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_63,1.0);
        piVar1 = (int *)FUN_008777a4((int)piVar1);
        FUN_008760cc(piVar1,'\x01');
        local_14 = (undefined1 *)((int)local_14 + 1);
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  iVar6 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x32c) + 0x34),DAT_0092d120);
  piVar1 = *(int **)(iVar6 + 0x18);
  uStackY_e4 = 0x8b1926;
  FUN_0087418c(*(int **)(piVar1[6] + 0x1c),3,extraout_ECX_64,0.6);
  FUN_00877770(piVar1,'\x01');
  piVar3 = (int *)FUN_008777a4((int)piVar1);
  FUN_00875f0c(piVar3,'\0');
  piVar3 = (int *)FUN_008777a4((int)piVar1);
  FUN_00875fb4(piVar3,'\x01');
  uStackY_e4 = 0x8b1966;
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),2,extraout_ECX_65,1.0);
  uStackY_e4 = 0x8b197b;
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),0,extraout_ECX_66,1.0);
  uStackY_e4 = 0x8b1993;
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),1,extraout_ECX_67,1.0);
  uStackY_e4 = 0x8b19ab;
  FUN_0087418c(*(int **)(piVar1[6] + 0x24),3,extraout_ECX_68,1.0);
  piVar1 = (int *)FUN_008777a4((int)piVar1);
  FUN_008760cc(piVar1,'\x03');
  FUN_00803b84(local_8);
  FUN_00803b84(local_c);
  *in_FS_OFFSET = (int)&DAT_008b1bf4;
  FUN_00804958((int *)&local_37c,10);
  FUN_00804958((int *)&local_350,5);
  FUN_00804958((int *)((int)register0x00000010 + -0x20),2);
  FUN_00804934((int *)&local_10);
  return;
}

