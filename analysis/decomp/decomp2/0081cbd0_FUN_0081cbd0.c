// 0081cbd0 FUN_0081cbd0 size=125

void FUN_0081cbd0(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  if (DAT_008c5864 == 0) {
    return;
  }
  puStack_18 = (undefined1 *)0x81cbed;
  piVar1 = (int *)FUN_00819724(DAT_008c5864);
  puStack_1c = &LAB_0081cc47;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar3 = piVar1[2] + -1;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar3) {
    do {
      piVar2 = (int *)FUN_00819334(piVar1,iVar3);
      if (piVar2[1] == param_1) {
        FUN_008191d4(piVar1,iVar3);
        FUN_00803b84(piVar2);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x81cc4e;
  puStack_1c = (undefined1 *)0x81cc46;
  FUN_00819788(DAT_008c5864);
  return;
}

