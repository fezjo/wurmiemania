// 0087d250 FUN_0087d250 size=124

undefined4 FUN_0087d250(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  float *pfVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  byte bVar7;
  
  bVar7 = 0;
  if ((*(byte *)(param_1 + 0x54) & 2) == 0) goto LAB_0087d2c5;
  FUN_0087d1b4(param_1);
  if (*(int *)(param_1 + 0x30) == 0) {
    iVar2 = FUN_0080273c(0x80);
    *(int *)(param_1 + 0x30) = iVar2;
    *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x30) + 0x40;
  }
  piVar1 = *(int **)(param_1 + 0x58);
  if (piVar1 == (int *)0x0) {
LAB_0087d2ac:
    puVar5 = *(undefined4 **)(param_1 + 0x38);
    puVar6 = *(undefined4 **)(param_1 + 0x30);
    for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
      puVar6 = puVar6 + (uint)bVar7 * -2 + 1;
    }
  }
  else {
    uVar3 = FUN_00803d10(piVar1,(int)PTR_PTR_0087a8d4);
    if ((char)uVar3 != '\0') goto LAB_0087d2ac;
    pfVar4 = (float *)FUN_0087d250((int)piVar1);
    FUN_00860cf4(*(float **)(param_1 + 0x38),pfVar4,*(undefined4 **)(param_1 + 0x30));
  }
  *(byte *)(param_1 + 0x54) = *(byte *)(param_1 + 0x54) & 0xfd;
  *(byte *)(param_1 + 0x54) = *(byte *)(param_1 + 0x54) | 4;
LAB_0087d2c5:
  return *(undefined4 *)(param_1 + 0x30);
}

