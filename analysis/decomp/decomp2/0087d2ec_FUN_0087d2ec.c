// 0087d2ec FUN_0087d2ec size=204

undefined4 FUN_0087d2ec(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  float *pfVar3;
  float *pfVar4;
  float extraout_ECX;
  undefined4 *puVar5;
  float *pfVar6;
  byte bVar7;
  float local_8c [16];
  float local_4c [16];
  
  bVar7 = 0;
  if ((*(byte *)(param_1 + 0x54) & 4) != 0) {
    uVar1 = FUN_00860610((int *)(*(int *)(param_1 + 0x50) + 0x18),(int *)PTR_DAT_008c3f3c);
    if ((char)uVar1 == '\0') {
      pfVar4 = (float *)FUN_0087d250(param_1);
      pfVar3 = *(float **)(param_1 + 0x34);
      pfVar6 = pfVar3;
      for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
        *pfVar6 = *pfVar4;
        pfVar4 = pfVar4 + (uint)bVar7 * -2 + 1;
        pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
      }
      FUN_008613d0(pfVar3);
    }
    else {
      if (*(int *)(param_1 + 0x30) == 0) {
        iVar2 = FUN_0080273c(0x80);
        *(int *)(param_1 + 0x30) = iVar2;
        *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x30) + 0x40;
      }
      FUN_0087d1b4(param_1);
      iVar2 = *(int *)(param_1 + 0x58);
      if (iVar2 == 0) {
        FUN_00861470(*(float **)(param_1 + 0x38),local_8c,extraout_ECX);
        pfVar3 = local_8c;
        puVar5 = *(undefined4 **)(param_1 + 0x34);
        for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar5 = *pfVar3;
          pfVar3 = pfVar3 + (uint)bVar7 * -2 + 1;
          puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
        }
      }
      else {
        FUN_00861470(*(float **)(param_1 + 0x38),local_4c,extraout_ECX);
        pfVar3 = (float *)FUN_0087d2ec(iVar2);
        FUN_00860918(pfVar3,local_4c,local_8c);
        pfVar3 = local_8c;
        puVar5 = *(undefined4 **)(param_1 + 0x34);
        for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar5 = *pfVar3;
          pfVar3 = pfVar3 + (uint)bVar7 * -2 + 1;
          puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
        }
      }
    }
    *(byte *)(param_1 + 0x54) = *(byte *)(param_1 + 0x54) & 0xfb;
  }
  return *(undefined4 *)(param_1 + 0x34);
}

