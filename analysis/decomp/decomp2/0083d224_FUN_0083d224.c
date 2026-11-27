// 0083d224 FUN_0083d224 size=238

void FUN_0083d224(int *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar5;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar6;
  undefined4 extraout_EDX_02;
  undefined3 uVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x83d23b;
  iVar1 = FUN_0083d5b8((int)param_1);
  if (iVar1 == 0) {
    return;
  }
  puStack_20 = (undefined1 *)0x83d24f;
  piVar2 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX);
  puStack_20 = (undefined1 *)0x83d25a;
  FUN_0083d120((int)param_1);
  puStack_24 = &LAB_0083d30b;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar1 = FUN_0083d5b8((int)param_1);
  uVar5 = extraout_ECX_00;
  uVar6 = extraout_EDX;
  if (-1 < iVar1 + -1) {
    iVar8 = 0;
    do {
      iVar3 = FUN_0083d57c((int)param_1,iVar8);
      uVar5 = extraout_ECX_01;
      uVar6 = extraout_EDX_00;
      if ((byte)(*(char *)(iVar3 + 0x5b) - 3U) < 2) {
        iVar3 = FUN_0083d57c((int)param_1,iVar8);
        FUN_00819188(piVar2,iVar3);
        uVar5 = extraout_ECX_02;
        uVar6 = extraout_EDX_01;
      }
      iVar8 = iVar8 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  FUN_00803d80(param_1,uVar6,uVar5);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &DAT_0083d312;
  while (0 < piVar2[2]) {
    puStack_24 = (undefined1 *)0x83d2cb;
    piVar4 = (int *)FUN_00819334(piVar2,piVar2[2] + -1);
    uVar7 = (undefined3)((uint)extraout_EDX_02 >> 8);
    if (*(char *)((int)piVar4 + 0x5b) == '\x03') {
      puStack_24 = (undefined1 *)0x83d2d8;
      FUN_008395d0(piVar4,CONCAT31(uVar7,4),extraout_ECX_03);
    }
    else {
      puStack_24 = (undefined1 *)0x83d2e1;
      FUN_008395d0(piVar4,CONCAT31(uVar7,3),extraout_ECX_03);
    }
    puStack_24 = (undefined1 *)0x83d2f0;
    FUN_008191d4(piVar2,piVar2[2] + -1);
  }
  puStack_24 = (undefined1 *)0x83d302;
  FUN_00803b84(piVar2);
  puStack_24 = (undefined1 *)0x83d30a;
  FUN_0083d128((int)param_1);
  return;
}

