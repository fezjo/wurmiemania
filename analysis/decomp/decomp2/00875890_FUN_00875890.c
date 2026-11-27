// 00875890 FUN_00875890 size=138

void FUN_00875890(int *param_1)

{
  bool bVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  if ((*(int *)(param_1[0xe] + 8) == 0) || (*(char *)((int)param_1 + 0x45) == '\0')) {
    return;
  }
  puStack_18 = (undefined1 *)0x8758b8;
  bVar1 = FUN_0086dd40(*(int *)(param_1[0xe] + 4));
  uVar2 = extraout_ECX;
  uVar3 = extraout_EDX;
  if (!bVar1) {
    puStack_18 = (undefined1 *)0x8758d1;
    FUN_0086e0fc(*(int **)(param_1[0xe] + 4));
    uVar2 = extraout_ECX_00;
    uVar3 = extraout_EDX_00;
  }
  puStack_1c = &LAB_00875914;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  *(undefined1 *)((int)param_1 + 0x45) = 0;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00803d80(param_1,uVar3,uVar2);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &DAT_0087591b;
  if (!bVar1) {
    puStack_1c = (undefined1 *)0x875913;
    FUN_0086e210(*(int **)(param_1[0xe] + 4));
  }
  return;
}

