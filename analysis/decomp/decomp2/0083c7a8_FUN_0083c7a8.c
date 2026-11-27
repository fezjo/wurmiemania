// 0083c7a8 FUN_0083c7a8 size=202

void FUN_0083c7a8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  if (*(int *)(param_1 + 0x19c) == 0) {
    return;
  }
  puStack_1c = (undefined1 *)0x83c7cf;
  piVar2 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
  puStack_20 = &LAB_0083c86c;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar5 = *(int *)(*(int *)(param_1 + 0x19c) + 8);
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00819558(piVar2,iVar5);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    iVar4 = iVar5;
    do {
      iVar3 = FUN_00819334(*(undefined4 **)(param_1 + 0x19c),iVar6);
      iVar1 = *(int *)(iVar3 + 0x1a0);
      if ((-1 < iVar1) && (iVar1 < iVar5)) {
        FUN_00819480(piVar2,iVar1,iVar3);
      }
      iVar6 = iVar6 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  if (-1 < iVar5 + -1) {
    iVar4 = 0;
    do {
      iVar6 = FUN_00819334(piVar2,iVar4);
      if (iVar6 != 0) {
        FUN_00840a1c(iVar6,(short)iVar4);
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x83c873;
  puStack_20 = (undefined1 *)0x83c86b;
  FUN_00803b84(piVar2);
  return;
}

