// 00828fb8 FUN_00828fb8 size=117

void FUN_00828fb8(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  if (param_1 == 0) {
    return;
  }
  puStack_14 = (undefined1 *)0x828fd1;
  puVar1 = (undefined4 *)FUN_00819724(DAT_008c27a8);
  puStack_18 = &LAB_00829028;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = puVar1[2] + -1;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar3) {
    do {
      piVar2 = (int *)FUN_00819334(puVar1,iVar3);
      if ((piVar2[0x16] != 0) && (*(int *)(*(int *)(piVar2[0x16] + 0x28) + 8) == param_1)) {
        FUN_0082909c(piVar2);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = (undefined1 *)0x82902f;
  puStack_18 = (undefined1 *)0x829027;
  FUN_00819788(DAT_008c27a8);
  return;
}

