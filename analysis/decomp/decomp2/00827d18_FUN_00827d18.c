// 00827d18 FUN_00827d18 size=269

void FUN_00827d18(int *param_1,undefined *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_44;
  undefined1 *puStackY_40;
  undefined1 *puStackY_3c;
  undefined4 in_stack_ffffffc8;
  uint **ppuVar3;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  byte *local_18;
  uint *local_14;
  undefined1 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = (byte *)0x0;
  local_8 = (uint *)0x0;
  puStack_2c = &LAB_00827e3c;
  puStack_30 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_30;
  FUN_008091f0(param_2,&local_8);
  FUN_00804e94(&local_8,1,1);
  iVar1 = FUN_00827854(DAT_008c27a4,local_8);
  if (iVar1 == 0) {
    local_14 = local_8;
    local_10 = 0xb;
    ppuVar3 = &local_14;
    in_stack_ffffffc8 = 0;
    puStackY_3c = (undefined1 *)0x827d85;
    FUN_00806798((undefined4 *)PTR_PTR_008c40ec,(int *)&local_18);
    puStackY_3c = (undefined1 *)0x827d94;
    iVar1 = FUN_0080c3e8((int)PTR_DAT_008230f0,'\x01',local_18,in_stack_ffffffc8,ppuVar3);
    puStackY_3c = (undefined1 *)0x827d99;
    iVar1 = FUN_00804350(iVar1);
  }
  puStackY_3c = (undefined1 *)0x827d9e;
  piVar2 = (int *)(**(code **)(iVar1 + 0x48))(iVar1,1);
  puStackY_40 = &LAB_00827ddb;
  uStackY_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_44;
  piVar2[7] = (int)param_1;
  puStackY_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = piVar2;
  iVar1 = FUN_00803d98(param_1,CONCAT22(extraout_var,0xfffc));
  piVar2[6] = iVar1;
  (**(code **)(*local_c + 0x4c))(local_c,param_2);
  *in_FS_OFFSET = uStackY_44;
  puStackY_3c = (undefined1 *)0x827dfa;
  FUN_00803b84((int *)param_1[3]);
  piVar2 = local_c;
  param_1[3] = (int)local_c;
  local_c[5] = (int)param_1;
  puStackY_3c = (undefined1 *)0x827e0e;
  iVar1 = FUN_00803d98(param_1,CONCAT22(extraout_var_00,0xfffd));
  piVar2[4] = iVar1;
  puStackY_3c = (undefined1 *)0x827e1e;
  FUN_00803d80(param_1,param_1,extraout_ECX);
  *in_FS_OFFSET = in_stack_ffffffc8;
  puStack_30 = &LAB_00827e43;
  FUN_00804934((int *)&local_18);
  FUN_00804934(&local_8);
  return;
}

