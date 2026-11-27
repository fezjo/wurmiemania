// 00820ec4 FUN_00820ec4 size=189

void FUN_00820ec4(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  char *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  local_c = (int *)0x0;
  local_10 = (char *)0x0;
  puStack_1c = &LAB_00820f81;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_008160fc(*(int **)(in_stack_00000004 + -0x10),*(int *)(in_stack_00000004 + -8),&local_8);
  if (local_8 == (undefined4 *)0x0) {
    iVar2 = in_stack_00000004;
    FUN_008207e4();
    FUN_00821840(*(int *)(in_stack_00000004 + -4),0xd,iVar2);
  }
  else {
    FUN_008062d4((int *)&local_c);
    uVar1 = FUN_0080dea8(local_8);
    if ((char)uVar1 != '\0') {
      iVar2 = (**(code **)(*local_c + 0xc))();
      FUN_00820b90(iVar2,(int *)&local_10,extraout_ECX,in_stack_00000004);
      FUN_008207e4();
      FUN_0081fe34(*(int *)(in_stack_00000004 + -4),local_10);
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00820f88;
  puStack_1c = (undefined1 *)0x820f70;
  FUN_00804934((int *)&local_10);
  puStack_1c = (undefined1 *)0x820f78;
  FUN_008062d4((int *)&local_c);
  puStack_1c = (undefined1 *)0x820f80;
  FUN_008062d4(&local_8);
  return;
}

