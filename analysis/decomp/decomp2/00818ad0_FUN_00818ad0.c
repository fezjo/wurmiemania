// 00818ad0 FUN_00818ad0 size=115

undefined4 FUN_00818ad0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x818ae8;
  puVar1 = (undefined4 *)FUN_00819724(DAT_008c5858);
  puStack_1c = &LAB_00818b3a;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar4 = puVar1[2] + -1;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar4) {
    do {
      iVar2 = FUN_00819334(puVar1,iVar4);
      if (param_1 == *(int *)(iVar2 + 4)) {
        uVar3 = *(undefined4 *)(iVar2 + 0xc);
        FUN_008043fc();
        return uVar3;
      }
      iVar4 = iVar4 + -1;
    } while (iVar4 != -1);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x818b41;
  puStack_1c = (undefined1 *)0x818b39;
  uVar3 = FUN_00819788(DAT_008c5858);
  return uVar3;
}

