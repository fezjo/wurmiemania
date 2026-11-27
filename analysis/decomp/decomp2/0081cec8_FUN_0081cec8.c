// 0081cec8 FUN_0081cec8 size=112

void FUN_0081cec8(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)0x81ceda;
  piVar1 = (int *)FUN_00819724(DAT_008c5864);
  puStack_18 = &LAB_0081cf38;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = piVar1[2] + -1;
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar3) {
    do {
      piVar2 = (int *)FUN_00819334(piVar1,iVar3);
      if ((piVar2[1] == *(int *)(param_1 + 4)) && (piVar2[3] == *(int *)(param_1 + 0xc))) {
        FUN_00803b84(piVar2);
        FUN_008191d4(piVar1,iVar3);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  *in_FS_OFFSET = uStack_1c;
  uStack_14 = &LAB_0081cf3f;
  puStack_18 = (undefined1 *)0x81cf37;
  FUN_00819788(DAT_008c5864);
  return;
}

