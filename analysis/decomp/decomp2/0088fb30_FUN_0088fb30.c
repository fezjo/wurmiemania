// 0088fb30 FUN_0088fb30 size=100

void FUN_0088fb30(int param_1)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_10 = &LAB_0088fb94;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  local_8 = param_1;
  FUN_00881ecc(*(int *)(param_1 + 0x30));
  piVar1 = *(int **)(local_8 + 0x54);
  *(undefined4 *)(local_8 + 0x54) = 0;
  piVar1[0xe] = *(int *)(local_8 + 0xb8);
  piVar1[0xf] = *(int *)(local_8 + 0xbc);
  FUN_00856230(piVar1);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_0088fb9b;
  if (*(char *)(local_8 + 0x5a) != '\0') {
    puStack_10 = (undefined1 *)0x88fb93;
    FUN_0088f394();
  }
  return;
}

