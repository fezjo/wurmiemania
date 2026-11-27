// 00840060 FUN_00840060 size=225

void FUN_00840060(int *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  undefined4 extraout_ECX;
  uint uVar5;
  undefined4 uVar6;
  
  *(undefined4 *)(param_2 + 0xc) = 1;
  FUN_008418d0(param_1,*(short *)(param_2 + 4));
  bVar1 = FUN_0083ffcc(param_1,param_2,extraout_ECX);
  if (bVar1) {
    return;
  }
  if ((*(byte *)(param_1 + 7) & 0x10) != 0) goto LAB_00840138;
  iVar2 = FUN_0083b254((int)param_1,0xb02e,(uint)*(ushort *)(param_2 + 4),param_1);
  if (iVar2 != 0) {
    return;
  }
  uVar5 = 0;
  uVar3 = (uint)*(ushort *)(param_2 + 4);
  if (uVar3 < 0x1c) {
    if ((uVar3 == 0x1b) || (uVar3 == 3)) {
LAB_008400e8:
      uVar5 = 4;
    }
    else if (uVar3 == 9) {
      uVar5 = 2;
    }
    else if (uVar3 == 0xd) goto LAB_008400e8;
  }
  else if (uVar3 - 0x25 < 4) {
    uVar5 = 1;
  }
  else if (uVar3 == 0x2b) goto LAB_008400e8;
  if (((uVar5 != 0) &&
      (iVar2 = FUN_0083b254((int)param_1,0xb01e,(uint)*(ushort *)(param_2 + 4),0), iVar2 == 0)) &&
     (uVar3 = FUN_0083b254((int)param_1,0x87,0,0), (uVar3 & uVar5) == 0)) {
    uVar6 = *(undefined4 *)(param_2 + 8);
    piVar4 = FUN_008509e8(param_1);
    iVar2 = FUN_0083b254((int)piVar4,0xb005,(uint)*(ushort *)(param_2 + 4),uVar6);
    if (iVar2 != 0) {
      return;
    }
  }
LAB_00840138:
  *(undefined4 *)(param_2 + 0xc) = 0;
  return;
}

