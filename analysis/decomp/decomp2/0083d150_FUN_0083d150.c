// 0083d150 FUN_0083d150 size=197

void FUN_0083d150(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x83d168;
  piVar1 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
  puStack_24 = &LAB_0083d215;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00839ac0(param_1);
  iVar3 = FUN_0083d5b8((int)param_1);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      piVar4 = (int *)FUN_0083d57c((int)param_1,iVar6);
      if (piVar4[1] == param_1[1]) {
        iVar5 = FUN_0083d57c((int)param_1,iVar6);
        FUN_00819188(piVar1,iVar5);
        FUN_0083982c(piVar4,(iVar2 - piVar4[0x12]) - piVar4[0x10]);
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  iVar2 = piVar1[2];
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      uVar7 = 0;
      iVar6 = FUN_00819334(piVar1,iVar3);
      FUN_0083b254(iVar6,0xb03e,0,uVar7);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0083d21c;
  puStack_24 = (undefined1 *)0x83d214;
  FUN_00803b84(piVar1);
  return;
}

