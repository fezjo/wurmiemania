// 00820490 FUN_00820490 size=189

void FUN_00820490(void)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = 0;
  puStack_20 = &LAB_0082054d;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_008160fc(*(int **)(in_stack_00000004 + -4),*(int *)(in_stack_00000004 + -8),&local_8);
  if (local_8 != (undefined4 *)0x0) {
    FUN_008062d4((int *)&local_10);
    uVar1 = FUN_0080dea8(local_8);
    if ((char)uVar1 != '\0') {
      local_c = (**(code **)(*local_10 + 0xc))();
      FUN_008203c4();
      goto LAB_00820527;
    }
  }
  if (*(char *)(in_stack_00000004 + -9) != '\0') {
    FUN_008160fc(*(int **)(in_stack_00000004 + -0x10),*(int *)(in_stack_00000004 + -8),&local_14);
  }
LAB_00820527:
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00820554;
  puStack_20 = (undefined1 *)0x82053c;
  FUN_008062d4(&local_14);
  puStack_20 = (undefined1 *)0x820544;
  FUN_008062d4((int *)&local_10);
  puStack_20 = (undefined1 *)0x82054c;
  FUN_008062d4(&local_8);
  return;
}

