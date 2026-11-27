// 0082d64c FUN_0082d64c size=229

void FUN_0082d64c(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 param_4,
                 undefined2 param_5)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined4 uVar3;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int *local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)0x0;
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_28 = &LAB_0082d731;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_2;
  if (param_3 != (undefined4 *)0x0) {
    FUN_00804988((int *)(param_1 + 0x24),param_3);
    puVar1 = puStack_24;
  }
  puStack_24 = puVar1;
  iVar2 = *(int *)(*(int *)(param_1 + 0x18) + 8);
  if (0 < iVar2) {
    if (iVar2 == 1) {
      iVar2 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x18),0);
      FUN_008062ec((int *)&local_c,*(int **)(iVar2 + 4));
      uVar3 = CONCAT22(extraout_var,param_5);
      FUN_00806318((int *)&local_10,local_c);
      (**(code **)(*local_10 + 0x40))(local_10,local_8,param_3,param_4,uVar3);
    }
    else {
      iVar2 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x18),0);
      FUN_008062ec((int *)&local_c,*(int **)(iVar2 + 4));
      uVar3 = CONCAT22(extraout_var_00,param_5);
      FUN_00806318((int *)&local_14,local_c);
      (**(code **)(*local_14 + 0x40))(local_14,local_8,param_3,param_4,uVar3);
    }
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0082d738;
  puStack_28 = (undefined1 *)0x82d728;
  FUN_008053e8((int *)&local_14,PTR_DAT_0082ceb0,2);
  puStack_28 = (undefined1 *)0x82d730;
  FUN_008062d4((int *)&local_c);
  return;
}

