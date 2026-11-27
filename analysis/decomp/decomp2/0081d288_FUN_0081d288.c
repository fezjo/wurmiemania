// 0081d288 FUN_0081d288 size=160

void FUN_0081d288(int param_1,int *param_2)

{
  undefined1 *puVar1;
  bool bVar2;
  char cVar3;
  int *piVar4;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  uint uVar5;
  uint extraout_ECX_09;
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
  undefined4 uVar6;
  undefined4 extraout_EDX_09;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x81d29b;
  (**(code **)(*param_2 + 0x20))();
  puStack_18 = &LAB_0081d328;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  bVar2 = FUN_0081ce2c(param_1,extraout_EDX,extraout_ECX);
  uVar5 = extraout_ECX_00;
  uVar6 = extraout_EDX_00;
  if (!bVar2) {
    FUN_00819ffc(param_2);
    uVar5 = extraout_ECX_01;
    uVar6 = extraout_EDX_01;
  }
  while( true ) {
    bVar2 = FUN_0081ce2c(param_1,uVar6,uVar5);
    if (bVar2) break;
    cVar3 = FUN_0081d170(param_1,extraout_EDX_09,extraout_ECX_09);
    uVar5 = extraout_ECX_02;
    uVar6 = extraout_EDX_02;
    if ((byte)(cVar3 - 2U) < 3) {
      FUN_0081dce0(param_1,extraout_EDX_02,extraout_ECX_02);
      uVar5 = extraout_ECX_03;
      uVar6 = extraout_EDX_03;
    }
    piVar4 = (int *)FUN_00819f30(param_2,uVar6,uVar5);
    FUN_0081dd90(param_1,extraout_EDX_04,extraout_ECX_04);
    uVar5 = extraout_ECX_05;
    uVar6 = extraout_EDX_05;
    while( true ) {
      bVar2 = FUN_0081ce2c(param_1,uVar6,uVar5);
      if (bVar2) break;
      FUN_0081defc((int *)param_1,piVar4);
      uVar5 = extraout_ECX_06;
      uVar6 = extraout_EDX_06;
    }
    FUN_0081dd98(param_1,extraout_EDX_07,extraout_ECX_07);
    uVar5 = extraout_ECX_08;
    uVar6 = extraout_EDX_08;
  }
  FUN_0081dd98(param_1,extraout_EDX_09,extraout_ECX_09);
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0081d32f;
  puStack_18 = (undefined1 *)0x81d327;
  (**(code **)(*param_2 + 0x24))(param_2,*param_2,puVar1);
  return;
}

