// 0088df34 FUN_0088df34 size=386

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088df34(int param_1,byte param_2,undefined4 *param_3,undefined4 *param_4)

{
  float *pfVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_24;
  int local_20;
  uint local_14;
  int local_10;
  
  iVar3 = FUN_00805a60(*(int *)(param_1 + 0x70));
  if (iVar3 == 0) {
    FUN_00805c1c((int *)(param_1 + 0x70),(int)PTR_DAT_0088cbc8,1,0x100);
    local_20 = FUN_0081a0a0(*(int *)(param_1 + 0x30));
    if (-1 < local_20 + -1) {
      local_10 = 0;
      do {
        iVar4 = FUN_0088d380(*(int *)(param_1 + 0x30),local_10);
        local_14 = (uint)*(byte *)(iVar4 + 0xc);
        iVar3 = *(int *)(iVar4 + 0x10);
        if (local_14 <= *(byte *)(iVar4 + 0xd)) {
          local_24 = (*(byte *)(iVar4 + 0xd) - local_14) + 1;
          do {
            pfVar1 = (float *)(*(int *)(param_1 + 0x70) + local_14 * 0x10);
            iVar4 = FUN_0088df08(param_1);
            iVar6 = (iVar3 % iVar4) * (*(int *)(param_1 + 0x38) + *(int *)(param_1 + 0x40));
            iVar4 = FUN_0088df08(param_1);
            iVar4 = (iVar3 / iVar4) * (*(int *)(param_1 + 0x3c) + *(int *)(param_1 + 0x44));
            *pfVar1 = (float)((_DAT_0088e0b8 + (float10)iVar6) / (float10)*(int *)(param_1 + 0x60));
            pfVar1[1] = (float)(((float10)*(int *)(param_1 + 100) - (_DAT_0088e0b8 + (float10)iVar4)
                                ) / (float10)*(int *)(param_1 + 100));
            iVar5 = FUN_0088d524(param_1,(byte)local_14);
            pfVar1[2] = (float)(((float10)(iVar5 + iVar6) - _DAT_0088e0b8) /
                               (float10)*(int *)(param_1 + 0x60));
            pfVar1[3] = (float)(((float10)*(int *)(param_1 + 100) -
                                ((float10)(iVar4 + *(int *)(param_1 + 0x3c)) - _DAT_0088e0b8)) /
                               (float10)*(int *)(param_1 + 100));
            iVar3 = iVar3 + 1;
            local_14 = local_14 + 1;
            local_24 = local_24 + -1;
          } while (local_24 != 0);
        }
        local_10 = local_10 + 1;
        local_20 = local_20 + -1;
      } while (local_20 != 0);
    }
  }
  puVar2 = (undefined4 *)(*(int *)(param_1 + 0x70) + (uint)param_2 * 0x10);
  *param_3 = *puVar2;
  param_3[1] = puVar2[1];
  *param_4 = puVar2[2];
  param_4[1] = puVar2[3];
  return;
}

