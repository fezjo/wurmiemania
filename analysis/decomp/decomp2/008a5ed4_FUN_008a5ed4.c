// 008a5ed4 FUN_008a5ed4 size=460

/* WARNING: Removing unreachable block (ram,0x008a5f7c) */

void FUN_008a5ed4(void)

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
  iVar13 = 0x30;
  iVar12 = 0x5c;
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
  iVar4 = iVar2 + -0x18;
  if (SBORROW4(iVar2,0x18)) {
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
  uVar11 = 12000;
  puVar5 = (uint *)&DAT_008a60b8;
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
  iVar12 = DAT_009054bc + -0x18;
  if (SBORROW4(DAT_009054bc,0x18)) {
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
  uVar11 = 0x2ee1;
  puVar5 = (uint *)&DAT_008a60c4;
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
  iVar2 = DAT_009054bc + -0x18;
  if (SBORROW4(DAT_009054bc,0x18)) {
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
  uVar11 = 0x2ee2;
  puVar5 = (uint *)&DAT_008a60d0;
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
  iVar2 = DAT_009054bc + -0x18;
  if (SBORROW4(DAT_009054bc,0x18)) {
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
  uVar11 = 0x2ee3;
  puVar5 = (uint *)&DAT_008a60dc;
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
  iVar2 = DAT_009054bc + -0x18;
  if (SBORROW4(DAT_009054bc,0x18)) {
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
  FUN_008949d8(DAT_009054b0,iVar13,iVar12,uVar6,uVar7,uVar8,uVar9,puVar5,uVar11);
  return;
}

