// 00841a48 FUN_00841a48 size=124

void FUN_00841a48(int *param_1,int param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (*(int *)(param_2 + 4) == 0) {
    return;
  }
  puStack_10 = (undefined1 *)0x841a6a;
  FUN_00825a2c(param_1[0x58]);
  puStack_14 = &LAB_00841ae3;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_1c = (undefined1 *)0x841a89;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00825d68((int *)param_1[0x58],*(int *)(param_2 + 4));
  puStack_20 = &LAB_00841ac0;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*param_1 + 0x8c))();
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00841ac7;
  puStack_20 = (undefined1 *)0x841abf;
  FUN_00825d68((int *)param_1[0x58],0);
  return;
}

