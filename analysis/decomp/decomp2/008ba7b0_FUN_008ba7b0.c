// 008ba7b0 FUN_008ba7b0 size=763

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008ba7b0(void)

{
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
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_114;
  undefined1 *puStack_110;
  undefined1 *puStack_10c;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_10c = local_108 + 0x104;
  local_8 = (uint *)0x0;
  puStack_110 = &LAB_008baaab;
  uStack_114 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_114;
  if (DAT_0090855f != '\0') {
    (**(code **)(*DAT_0092cf30 + 0x3c))(DAT_0092cf30,0);
    (**(code **)(*DAT_0092cf34 + 0x3c))(DAT_0092cf34,0);
    (**(code **)(*DAT_0092cf38 + 0x3c))(DAT_0092cf38,0);
    FUN_00803598(DAT_0092cf28 % 10,(char *)local_108);
    FUN_00804b98(&local_8,local_108);
    FUN_0087783c(DAT_0092cf2c[0x24],local_8);
    FUN_0086cdb8((int *)DAT_0092cf2c[0x11],0,extraout_ECX,0x43820000);
    (**(code **)(*DAT_0092cf2c + 0x3c))(DAT_0092cf2c,1);
    if (9 < DAT_0092cf28) {
      FUN_00803598((DAT_0092cf28 / 10) % 10,(char *)local_108);
      FUN_00804b98(&local_8,local_108);
      FUN_0087783c(DAT_0092cf30[0x24],local_8);
      FUN_0086cdb8((int *)DAT_0092cf30[0x11],0,extraout_ECX_00,0x43820000);
      FUN_0086cdb8((int *)DAT_0092cf2c[0x11],0,extraout_ECX_01,
                   (int)(*(float *)(DAT_0092cf2c[0x11] + 0x18) + _DAT_008baab8));
      (**(code **)(*DAT_0092cf30 + 0x3c))(DAT_0092cf30,1);
    }
    if (99 < DAT_0092cf28) {
      FUN_00803598((DAT_0092cf28 / 100) % 10,(char *)local_108);
      FUN_00804b98(&local_8,local_108);
      FUN_0087783c(DAT_0092cf34[0x24],local_8);
      FUN_0086cdb8((int *)DAT_0092cf34[0x11],0,extraout_ECX_02,0x43820000);
      FUN_0086cdb8((int *)DAT_0092cf2c[0x11],0,extraout_ECX_03,
                   (int)(*(float *)(DAT_0092cf2c[0x11] + 0x18) + _DAT_008baab8));
      FUN_0086cdb8((int *)DAT_0092cf30[0x11],0,extraout_ECX_04,
                   (int)(*(float *)(DAT_0092cf30[0x11] + 0x18) + _DAT_008baab8));
      (**(code **)(*DAT_0092cf34 + 0x3c))(DAT_0092cf34,1);
    }
    if (999 < DAT_0092cf28) {
      FUN_00803598((DAT_0092cf28 / 1000) % 10,(char *)local_108);
      FUN_00804b98(&local_8,local_108);
      FUN_0087783c(DAT_0092cf38[0x24],local_8);
      FUN_0086cdb8((int *)DAT_0092cf38[0x11],0,extraout_ECX_05,0x43820000);
      FUN_0086cdb8((int *)DAT_0092cf2c[0x11],0,extraout_ECX_06,
                   (int)(*(float *)(DAT_0092cf2c[0x11] + 0x18) + _DAT_008baab8));
      FUN_0086cdb8((int *)DAT_0092cf30[0x11],0,extraout_ECX_07,
                   (int)(*(float *)(DAT_0092cf30[0x11] + 0x18) + _DAT_008baab8));
      FUN_0086cdb8((int *)DAT_0092cf34[0x11],0,extraout_ECX_08,
                   (int)(*(float *)(DAT_0092cf34[0x11] + 0x18) + _DAT_008baab8));
      (**(code **)(*DAT_0092cf38 + 0x3c))(DAT_0092cf38,1);
    }
  }
  *in_FS_OFFSET = uStack_114;
  puStack_10c = &LAB_008baab2;
  puStack_110 = (undefined1 *)0x8baaaa;
  FUN_00804934(&local_8);
  return;
}

