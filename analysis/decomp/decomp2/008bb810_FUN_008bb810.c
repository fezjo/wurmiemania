// 008bb810 FUN_008bb810 size=1086

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008bb810(void)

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
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_118;
  undefined1 *puStack_114;
  undefined1 *puStack_110;
  byte local_10c [256];
  uint local_c;
  undefined4 local_8;
  
  puStack_110 = local_10c + 0x108;
  local_8 = (uint *)0x0;
  puStack_114 = &LAB_008bbc4e;
  uStack_118 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_118;
  if (DAT_00908560 != '\0') {
    local_c = FUN_00802b54();
    if ((int)local_c >> 0x1f != extraout_EDX) {
      local_c = thunk_FUN_00802898(local_c);
    }
    FUN_00803598(local_c,(char *)local_10c);
    FUN_00804b98(&local_8,local_10c);
    (**(code **)(*DAT_0092cf40 + 0x3c))(DAT_0092cf40,0);
    (**(code **)(*DAT_0092cf44 + 0x3c))(DAT_0092cf44,0);
    (**(code **)(*DAT_0092cf48 + 0x3c))(DAT_0092cf48,0);
    (**(code **)(*DAT_0092cf4c + 0x3c))(DAT_0092cf4c,0);
    FUN_00803598((int)local_c % 10,(char *)local_10c);
    FUN_00804b98(&local_8,local_10c);
    FUN_0087783c(DAT_0092cf3c[0x24],local_8);
    FUN_0086cdb8((int *)DAT_0092cf3c[0x11],0,extraout_ECX,0x43e10000);
    (**(code **)(*DAT_0092cf3c + 0x3c))(DAT_0092cf3c,1);
    if (9 < (int)local_c) {
      FUN_00803598(((int)local_c / 10) % 10,(char *)local_10c);
      FUN_00804b98(&local_8,local_10c);
      FUN_0087783c(DAT_0092cf40[0x24],local_8);
      FUN_0086cdb8((int *)DAT_0092cf40[0x11],0,extraout_ECX_00,0x43e10000);
      FUN_0086cdb8((int *)DAT_0092cf3c[0x11],0,extraout_ECX_01,
                   (int)(*(float *)(DAT_0092cf3c[0x11] + 0x18) + _DAT_008bbc5c));
      (**(code **)(*DAT_0092cf40 + 0x3c))(DAT_0092cf40,1);
    }
    if (99 < (int)local_c) {
      FUN_00803598(((int)local_c / 100) % 10,(char *)local_10c);
      FUN_00804b98(&local_8,local_10c);
      FUN_0087783c(DAT_0092cf44[0x24],local_8);
      FUN_0086cdb8((int *)DAT_0092cf44[0x11],0,extraout_ECX_02,0x43e10000);
      FUN_0086cdb8((int *)DAT_0092cf3c[0x11],0,extraout_ECX_03,
                   (int)(*(float *)(DAT_0092cf3c[0x11] + 0x18) + _DAT_008bbc5c));
      FUN_0086cdb8((int *)DAT_0092cf40[0x11],0,extraout_ECX_04,
                   (int)(*(float *)(DAT_0092cf40[0x11] + 0x18) + _DAT_008bbc5c));
      (**(code **)(*DAT_0092cf44 + 0x3c))(DAT_0092cf44,1);
    }
    if (999 < (int)local_c) {
      FUN_00803598(((int)local_c / 1000) % 10,(char *)local_10c);
      FUN_00804b98(&local_8,local_10c);
      FUN_0087783c(DAT_0092cf48[0x24],local_8);
      FUN_0086cdb8((int *)DAT_0092cf48[0x11],0,extraout_ECX_05,0x43e10000);
      FUN_0086cdb8((int *)DAT_0092cf3c[0x11],0,extraout_ECX_06,
                   (int)(*(float *)(DAT_0092cf3c[0x11] + 0x18) + _DAT_008bbc5c));
      FUN_0086cdb8((int *)DAT_0092cf40[0x11],0,extraout_ECX_07,
                   (int)(*(float *)(DAT_0092cf40[0x11] + 0x18) + _DAT_008bbc5c));
      FUN_0086cdb8((int *)DAT_0092cf44[0x11],0,extraout_ECX_08,
                   (int)(*(float *)(DAT_0092cf44[0x11] + 0x18) + _DAT_008bbc5c));
      (**(code **)(*DAT_0092cf48 + 0x3c))(DAT_0092cf48,1);
    }
    if (9999 < (int)local_c) {
      FUN_00803598(((int)local_c / 10000) % 10,(char *)local_10c);
      FUN_00804b98(&local_8,local_10c);
      FUN_0087783c(DAT_0092cf4c[0x24],local_8);
      FUN_0086cdb8((int *)DAT_0092cf4c[0x11],0,extraout_ECX_09,0x43e10000);
      FUN_0086cdb8((int *)DAT_0092cf3c[0x11],0,extraout_ECX_10,
                   (int)(*(float *)(DAT_0092cf3c[0x11] + 0x18) + _DAT_008bbc5c));
      FUN_0086cdb8((int *)DAT_0092cf40[0x11],0,extraout_ECX_11,
                   (int)(*(float *)(DAT_0092cf40[0x11] + 0x18) + _DAT_008bbc5c));
      FUN_0086cdb8((int *)DAT_0092cf44[0x11],0,extraout_ECX_12,
                   (int)(*(float *)(DAT_0092cf44[0x11] + 0x18) + _DAT_008bbc5c));
      FUN_0086cdb8((int *)DAT_0092cf48[0x11],0,extraout_ECX_13,
                   (int)(*(float *)(DAT_0092cf48[0x11] + 0x18) + _DAT_008bbc5c));
      (**(code **)(*DAT_0092cf4c + 0x3c))(DAT_0092cf4c,1);
    }
  }
  *in_FS_OFFSET = uStack_118;
  puStack_110 = &LAB_008bbc55;
  puStack_114 = (undefined1 *)0x8bbc4d;
  FUN_00804934(&local_8);
  return;
}

