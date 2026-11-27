// 00822a80 FUN_00822a80 size=85

void FUN_00822a80(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)0x822a90;
  puVar1 = (undefined4 *)FUN_00819724(DAT_008c5858);
  puStack_18 = &LAB_00822ad5;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = puVar1[2];
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      piVar2 = (int *)FUN_00819334(puVar1,iVar4);
      FUN_00803b84(piVar2);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  *in_FS_OFFSET = uStack_1c;
  uStack_14 = &LAB_00822adc;
  puStack_18 = (undefined1 *)0x822ad4;
  FUN_00819788(DAT_008c5858);
  return;
}

