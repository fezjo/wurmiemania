// 008a5a78 FUN_008a5a78 size=967

/* WARNING: Removing unreachable block (ram,0x008a5b23) */

void FUN_008a5a78(void)

{
  uint uVar1;
  int iVar2;
  int extraout_ECX;
  int iVar3;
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
  int extraout_EDX;
  int iVar4;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int extraout_EDX_10;
  int extraout_EDX_11;
  int extraout_EDX_12;
  int extraout_EDX_13;
  int extraout_EDX_14;
  int extraout_EDX_15;
  int extraout_EDX_16;
  int extraout_EDX_17;
  int extraout_EDX_18;
  int extraout_EDX_19;
  int extraout_EDX_20;
  int extraout_EDX_21;
  uint *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined1 uVar9;
  char *pcVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  
  *(undefined4 *)(DAT_009054b0 + 0x10) = 2;
  uVar1 = DAT_009054b0;
  *(undefined4 *)(DAT_009054b0 + 0x14) = DAT_009054b4;
  iVar13 = 0x44;
  iVar12 = 0xbc;
  uVar11 = 60000;
  pcVar10 = "empty";
  uVar9 = 0;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0xe;
  if (SBORROW4(DAT_009054c0,0xe)) {
    uVar9 = 0;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX;
  }
  iVar3 = iVar2 + -0x30;
  if (SBORROW4(iVar2,0x30)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar3 = extraout_ECX_00;
  }
  iVar2 = DAT_009054bc + -0x10;
  if (SBORROW4(DAT_009054bc,0x10)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar3 = extraout_ECX_01;
    iVar2 = extraout_EDX;
  }
  iVar4 = iVar2 + -0x22;
  if (SBORROW4(iVar2,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar3 = extraout_ECX_02;
    iVar4 = extraout_EDX_00;
  }
  iVar2 = iVar4 + 0x10;
  if (SCARRY4(iVar4,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar3 = extraout_ECX_03;
    iVar2 = extraout_EDX_01;
  }
  uVar1 = FUN_00894a58(DAT_009054b0,iVar2,iVar3,uVar6,uVar7,uVar8,uVar9,(uint *)pcVar10,uVar11,
                       iVar12,iVar13);
  uVar11 = 0x2bc0;
  puVar5 = (uint *)&DAT_008a5e58;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_04;
  }
  iVar12 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_05;
    iVar12 = extraout_EDX_02;
  }
  iVar13 = iVar12 + 0x10;
  if (SCARRY4(iVar12,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_06;
    iVar13 = extraout_EDX_03;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar2,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc1;
  puVar5 = (uint *)&DAT_008a5e64;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_07;
  }
  iVar12 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_08;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_09;
    iVar2 = extraout_EDX_04;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_10;
    iVar13 = extraout_EDX_05;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc2;
  puVar5 = (uint *)&DAT_008a5e70;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_11;
  }
  iVar12 = iVar2 + 0x20;
  if (SCARRY4(iVar2,0x20)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_12;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_13;
    iVar2 = extraout_EDX_06;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_14;
    iVar13 = extraout_EDX_07;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc3;
  puVar5 = (uint *)&DAT_008a5e7c;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_15;
  }
  iVar12 = iVar2 + 0x30;
  if (SCARRY4(iVar2,0x30)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_16;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_17;
    iVar2 = extraout_EDX_08;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_18;
    iVar13 = extraout_EDX_09;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc4;
  puVar5 = (uint *)&DAT_008a5e88;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_19;
  }
  iVar12 = iVar2 + 0x40;
  if (SCARRY4(iVar2,0x40)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_20;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_21;
    iVar2 = extraout_EDX_10;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_22;
    iVar13 = extraout_EDX_11;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc5;
  puVar5 = (uint *)&DAT_008a5e94;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_23;
  }
  iVar12 = iVar2 + 0x50;
  if (SCARRY4(iVar2,0x50)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_24;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_25;
    iVar2 = extraout_EDX_12;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_26;
    iVar13 = extraout_EDX_13;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc6;
  puVar5 = (uint *)&DAT_008a5ea0;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_27;
  }
  iVar12 = iVar2 + 0x60;
  if (SCARRY4(iVar2,0x60)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_28;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_29;
    iVar2 = extraout_EDX_14;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_30;
    iVar13 = extraout_EDX_15;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc7;
  puVar5 = (uint *)&DAT_008a5eac;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_31;
  }
  iVar12 = iVar2 + 0x70;
  if (SCARRY4(iVar2,0x70)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_32;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_33;
    iVar2 = extraout_EDX_16;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_34;
    iVar13 = extraout_EDX_17;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc8;
  puVar5 = (uint *)&DAT_008a5ebc;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_35;
  }
  iVar12 = iVar2 + 0x80;
  if (SCARRY4(iVar2,0x80)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_36;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_37;
    iVar2 = extraout_EDX_18;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_38;
    iVar13 = extraout_EDX_19;
  }
  uVar1 = FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  uVar11 = 0x2bc9;
  puVar5 = (uint *)&DAT_008a5ecc;
  uVar9 = 1;
  uVar8 = 0x3ff00000;
  uVar7 = 0;
  uVar6 = 2;
  iVar2 = DAT_009054c0 + -0x30;
  if (SBORROW4(DAT_009054c0,0x30)) {
    uVar9 = 1;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_39;
  }
  iVar12 = iVar2 + 0x90;
  if (SCARRY4(iVar2,0x90)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_40;
  }
  iVar2 = DAT_009054bc + -0x22;
  if (SBORROW4(DAT_009054bc,0x22)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_41;
    iVar2 = extraout_EDX_20;
  }
  iVar13 = iVar2 + 0x10;
  if (SCARRY4(iVar2,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar12 = extraout_ECX_42;
    iVar13 = extraout_EDX_21;
  }
  FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  return;
}

