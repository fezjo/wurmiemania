// 008717ac FUN_008717ac size=221

int * FUN_008717ac(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int extraout_ECX;
  int iVar6;
  int iVar7;
  int iVar8;
  int iStack_14;
  int iStack_10;
  
  piVar2 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',param_3);
  FUN_0082b248(piVar2,7);
  (**(code **)(*piVar2 + 0x40))(piVar2,*(undefined4 *)(param_1 + 8));
  (**(code **)(*piVar2 + 0x34))(piVar2,*(undefined4 *)(param_1 + 0xc));
  iStack_10 = *(int *)(param_1 + 0xc);
  if (0 < iStack_10) {
    iVar5 = *(int *)(param_1 + 8) * 4 * (iStack_10 + -1);
    iVar6 = *(int *)(param_1 + 4) + iVar5;
    if (-1 < iStack_10 + -1) {
      iStack_14 = 0;
      do {
        iVar3 = FUN_00870ed8(piVar2,iStack_14,iVar5);
        iVar8 = *(int *)(param_1 + 8);
        iVar5 = extraout_ECX;
        if (-1 < iVar8 + -1) {
          iVar7 = 0;
          do {
            iVar4 = iVar7 * 4;
            *(undefined1 *)(iVar3 + iVar4) = *(undefined1 *)(iVar6 + 2 + iVar4);
            *(undefined1 *)(iVar3 + 1 + iVar4) = *(undefined1 *)(iVar6 + 1 + iVar4);
            *(undefined1 *)(iVar3 + 2 + iVar4) = *(undefined1 *)(iVar6 + iVar4);
            uVar1 = *(undefined1 *)(iVar6 + 3 + iVar4);
            iVar5 = CONCAT31((int3)((uint)iVar5 >> 8),uVar1);
            *(undefined1 *)(iVar3 + 3 + iVar4) = uVar1;
            iVar7 = iVar7 + 1;
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
        }
        iVar6 = iVar6 + *(int *)(param_1 + 8) * -4;
        iStack_14 = iStack_14 + 1;
        iStack_10 = iStack_10 + -1;
      } while (iStack_10 != 0);
    }
  }
  return piVar2;
}

