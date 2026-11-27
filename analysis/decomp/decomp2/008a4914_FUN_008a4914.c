// 008a4914 FUN_008a4914 size=204

void FUN_008a4914(void)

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
  int extraout_EDX;
  int iVar4;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 uVar8;
  char *pcVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  
  *(undefined4 *)(DAT_009054b0 + 0x10) = 2;
  uVar1 = DAT_009054b0;
  *(undefined4 *)(DAT_009054b0 + 0x14) = DAT_009054b4;
  iVar12 = 0x8a;
  iVar11 = 0x30;
  uVar10 = 60000;
  pcVar9 = "empty";
  uVar8 = 0;
  uVar7 = 0x3ff00000;
  uVar6 = 0;
  uVar5 = 2;
  iVar2 = DAT_009054c0 + -0xe;
  if (SBORROW4(DAT_009054c0,0xe)) {
    uVar8 = 0;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX;
  }
  iVar3 = iVar2 + 0x20;
  if (SCARRY4(iVar2,0x20)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar3 = extraout_ECX_00;
  }
  iVar2 = DAT_009054bc + -0x10;
  if (SBORROW4(DAT_009054bc,0x10)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar3 = extraout_ECX_01;
    iVar2 = extraout_EDX;
  }
  iVar4 = iVar2 + -0x45;
  if (SBORROW4(iVar2,0x45)) {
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
  uVar1 = FUN_00894a58(DAT_009054b0,iVar2,iVar3,uVar5,uVar6,uVar7,uVar8,(uint *)pcVar9,uVar10,iVar11
                       ,iVar12);
  uVar10 = 70000;
  pcVar9 = "press_a_key";
  uVar8 = 0;
  uVar7 = 0x3ff00000;
  uVar6 = 0;
  uVar5 = 2;
  iVar2 = DAT_009054c0 + 0x20;
  if (SCARRY4(DAT_009054c0,0x20)) {
    uVar8 = 0;
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_04;
  }
  iVar11 = DAT_009054bc + -0x45;
  if (SBORROW4(DAT_009054bc,0x45)) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_05;
    iVar11 = extraout_EDX_02;
  }
  iVar12 = iVar11 + 0x10;
  if (SCARRY4(iVar11,0x10)) {
    thunk_FUN_00802898(uVar1);
    iVar2 = extraout_ECX_06;
    iVar12 = extraout_EDX_03;
  }
  FUN_008949d8(DAT_009054b0,iVar12,iVar2,uVar5,uVar6,uVar7,uVar8,(uint *)pcVar9,uVar10);
  return;
}

