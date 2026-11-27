// 0084618c FUN_0084618c size=140

undefined4 FUN_0084618c(int param_1,int param_2)

{
  int *piVar1;
  byte bVar2;
  short sVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar7;
  int iVar8;
  
  bVar2 = FUN_008508f0(*(uint *)(param_2 + 8));
  sVar3 = FUN_00849100(*(short *)(param_2 + 4),bVar2);
  if ((sVar3 != 0) && (iVar7 = *(int *)(*(int *)(param_1 + 0x30) + 8), -1 < iVar7 + -1)) {
    iVar8 = 0;
    do {
      piVar1 = *(int **)(*(int *)(*(int *)(param_1 + 0x30) + 4) + iVar8 * 4);
      uVar4 = FUN_00803d10(piVar1,(int)PTR_PTR_00845b1c);
      if ((char)uVar4 != '\0') {
        if (sVar3 == (short)piVar1[0x21]) {
LAB_00846203:
          uVar4 = (**(code **)(*piVar1 + 0x50))();
          return uVar4;
        }
        if (piVar1[0x24] != 0) {
          piVar5 = (int *)FUN_00846994((int)piVar1,extraout_EDX,extraout_ECX);
          iVar6 = FUN_008469f4(piVar5,sVar3);
          if (iVar6 != -1) goto LAB_00846203;
        }
      }
      iVar8 = iVar8 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  return 0;
}

