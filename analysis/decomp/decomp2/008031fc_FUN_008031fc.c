// 008031fc FUN_008031fc size=105

uint FUN_008031fc(undefined *param_1)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  
  if (*(short *)(param_1 + 4) != -0x284f) {
    bVar2 = FUN_008031c0(param_1);
    if (!bVar2) goto LAB_0080325e;
  }
  uVar4 = *(uint *)(param_1 + 0xc);
  if (*(uint *)(param_1 + 0x10) <= uVar4) {
    iVar3 = (**(code **)(param_1 + 0x1c))();
    if (iVar3 != 0) {
      FUN_008028c4(iVar3);
      goto LAB_0080325e;
    }
    uVar4 = *(uint *)(param_1 + 0xc);
    if (*(uint *)(param_1 + 0x10) <= uVar4) {
      if ((*(ushort *)(param_1 + 6) & 1) != 0) {
        *(undefined1 *)(uVar4 + *(int *)(param_1 + 0x14)) = 0x1a;
        *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
      }
      goto LAB_0080325e;
    }
  }
  bVar1 = *(byte *)(uVar4 + *(int *)(param_1 + 0x14));
  if (((*(ushort *)(param_1 + 6) & 1) == 0) || (bVar1 != 0x1a)) {
    *(uint *)(param_1 + 0xc) = uVar4 + 1;
    return (uint)bVar1;
  }
LAB_0080325e:
  return CONCAT31(CONCAT21((short)((uint)param_1 >> 0x10),0x1a),0x1a);
}

