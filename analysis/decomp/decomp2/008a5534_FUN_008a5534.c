// 008a5534 FUN_008a5534 size=473

void FUN_008a5534(void)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  *(undefined4 *)(DAT_009054b0 + 0x10) = 2;
  *(undefined4 *)(DAT_009054b0 + 0x14) = DAT_009054b4;
  FUN_00894a58(DAT_009054b0,0xce,0x155,2,0,0x3ff00000,0,(uint *)"empty",60000,0x80,0x104);
  FUN_008949d8(DAT_009054b0,0xde,0x165,2,0,0x3ff00000,1,(uint *)"into_the_middle",0x2a94);
  FUN_008949d8(DAT_009054b0,0xde,0x175,2,0,0x3ff00000,1,(uint *)"away_from_the_middle",0x2a95);
  FUN_008949d8(DAT_009054b0,0xde,0x185,2,0,0x3ff00000,1,(uint *)"circle",0x2a96);
  FUN_008949d8(DAT_009054b0,0xde,0x195,2,0,0x3ff00000,1,(uint *)"proportional_random",0x2a97);
  FUN_008949d8(DAT_009054b0,0xde,0x1a5,2,0,0x3ff00000,1,(uint *)"random",0x2a98);
  FUN_008949d8(DAT_009054b0,0xde,0x1b6,2,0,0x3ff00000,1,(uint *)&DAT_008a579c,0x2a99);
  DAT_00908d84 = (int *)FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,extraout_ECX);
  FUN_008777fc(DAT_00908d84[0x24],*(undefined4 *)(DAT_008c87b4 + 0x32c));
  FUN_00888ce4(DAT_00908d84,extraout_EDX,extraout_ECX_00,64.0);
  FUN_00888cbc(DAT_00908d84,extraout_EDX_00,extraout_ECX_01,64.0);
  FUN_0086cdb8((int *)DAT_00908d84[0x11],0,extraout_ECX_02,0x43f80000);
  FUN_0086cdb8((int *)DAT_00908d84[0x11],1,extraout_ECX_03,0x43a50000);
  (**(code **)(*DAT_00908d84 + 0x3c))(DAT_00908d84,1);
  return;
}

