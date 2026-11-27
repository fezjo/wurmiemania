// 00879894 FUN_00879894 size=261

void FUN_00879894(int param_1,uint *param_2,uint *param_3,char param_4)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  uint *local_10c;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_11c = local_108 + 0x104;
  local_10c = (uint *)0x0;
  local_8 = (uint *)0x0;
  puStack_120 = &LAB_00879999;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  puVar1 = (undefined4 *)FUN_00878b4c(*(int **)(param_1 + 0x34),0,param_3);
  FUN_008787b4(puVar1,param_2);
  piVar2 = (int *)FUN_008777a4(puVar1[6]);
  FUN_00875fa4(piVar2,'\x05');
  FUN_00875f94(piVar2,'\x01');
  FUN_00875fb4(piVar2,'\x01');
  FUN_00875fc4(piVar2,'\0');
  if (param_4 == '\0') {
    FUN_00803ad4((int)PTR_PTR_008727d8,local_108);
    FUN_00804b98((int *)&local_10c,local_108);
    FUN_00875e3c(piVar2,local_10c);
    FUN_00874f78((int *)piVar2[9],param_3);
  }
  else {
    FUN_00803ad4((int)PTR_PTR_008726e8,local_108);
    FUN_00804b98(&local_8,local_108);
    FUN_00875e3c(piVar2,local_8);
    if (param_3 != (uint *)0x0) {
      FUN_00803d80((int *)piVar2[9],param_3,extraout_ECX);
    }
  }
  *in_FS_OFFSET = uStack_124;
  puStack_11c = &LAB_008799a0;
  puStack_120 = (undefined1 *)0x879990;
  FUN_00804934((int *)&local_10c);
  puStack_120 = (undefined1 *)0x879998;
  FUN_00804934(&local_8);
  return;
}

