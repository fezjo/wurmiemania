// 00859734 FUN_00859734 size=201

void FUN_00859734(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint uVar4;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int *in_FS_OFFSET;
  int iStack_2c;
  undefined1 *puStack_28;
  uint uStack_24;
  int local_20;
  undefined1 *puStack_1c;
  int iStack_18;
  
  iStack_18 = (int)register0x00000010 + -4;
  *(undefined1 *)(param_1 + 0xa5) = 1;
  puStack_1c = &LAB_00859812;
  local_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_20;
  uStack_24 = 0x859760;
  FUN_00808880(FUN_0085059c);
  piVar1 = *(int **)(param_1 + 0x44);
  if (piVar1 != (int *)0x0) {
    if (*(int *)PTR_DAT_008c3e58 == 3) {
      uStack_24 = 0x859790;
      FUN_00853d80(piVar1,2);
      uVar4 = extraout_ECX_00;
      iStack_2c = extraout_EDX;
    }
    else {
      iStack_2c = *(int *)PTR_DAT_008c3e58 + -7;
      uVar4 = extraout_ECX;
      if (iStack_2c == 0) {
        *(undefined1 *)((int)piVar1 + 0x22b) = 1;
      }
    }
    uStack_24 = uVar4;
    if (*(char *)(param_1 + 0x5b) != '\0') {
      if (*(char *)((int)*(int **)(param_1 + 0x44) + 0x22b) == '\x01') {
        uStack_24 = 0x8597b0;
        FUN_0085905c(param_1);
        uStack_24 = extraout_ECX_01;
        iStack_2c = extraout_EDX_00;
      }
      else {
        uStack_24 = 0x8597b9;
        FUN_00852c88(*(int **)(param_1 + 0x44),CONCAT31((int3)((uint)iStack_2c >> 8),1),uVar4);
        uStack_24 = extraout_ECX_02;
        iStack_2c = extraout_EDX_01;
      }
    }
    do {
      puStack_28 = &LAB_008597d9;
      iVar2 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&iStack_2c;
      iVar3 = iStack_2c;
      iStack_2c = iVar2;
      uVar4 = uStack_24;
      uStack_24 = (int)register0x00000010 - 4;
      FUN_008595a0(param_1,iVar3,uVar4);
      *in_FS_OFFSET = iStack_2c;
    } while (*(char *)(param_1 + 0x9c) == '\0');
  }
  *in_FS_OFFSET = local_20;
  *(undefined1 *)(param_1 + 0xa5) = 0;
  return;
}

