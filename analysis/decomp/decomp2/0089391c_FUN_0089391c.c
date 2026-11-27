// 0089391c FUN_0089391c size=545

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089391c(int param_1,undefined4 param_2,undefined4 param_3,float param_4,float param_5,
                 float param_6,double param_7)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar2;
  undefined4 *puVar3;
  float *pfVar4;
  float *pfVar5;
  float *pfVar6;
  undefined4 *puVar7;
  float *pfVar8;
  byte bVar9;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 fVar10;
  float10 fVar11;
  float10 in_ST5;
  float10 fVar12;
  float10 fVar13;
  float10 in_ST6;
  float afStackY_1818 [1520];
  float fVar14;
  float fVar15;
  float local_3c;
  float local_2c;
  float local_1c;
  float local_c;
  int local_8;
  
  bVar9 = 0;
  local_8 = 0;
  iVar2 = 0;
  while (local_8 < *(int *)(param_1 + 100)) {
    *(float *)(*(int *)(param_1 + 0x34) + 0x24 + iVar2 * 0x2c) =
         *(float *)(*(int *)(param_1 + 0x34) + 0x24 + iVar2 * 0x2c) - (float)param_7;
    if (_DAT_00893b40 < *(float *)(*(int *)(param_1 + 0x34) + 0x24 + iVar2 * 0x2c)) {
      pfVar4 = (float *)(*(int *)(param_1 + 0x34) + iVar2 * 0x2c);
      FUN_0085fd1c(pfVar4 + 4,(float *)(*(int *)(param_1 + 0x38) + 0x18),&stack0xffffffc4,
                   (float)param_7,1.0);
      pfVar5 = pfVar4 + (uint)bVar9 * -2 + 5;
      pfVar4[4] = local_3c;
      *pfVar5 = afStackY_1818[(uint)bVar9 * -2 + 0x5f8];
      pfVar5[(uint)bVar9 * -2 + 1] = afStackY_1818[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
      (pfVar5 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (afStackY_1818 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
      FUN_0085fd1c(pfVar4,pfVar4 + 4,&stack0xffffffc4,(float)param_7,1.0);
      pfVar5 = pfVar4 + (uint)bVar9 * -2 + 1;
      *pfVar4 = local_3c;
      *pfVar5 = afStackY_1818[(uint)bVar9 * -2 + 0x5f8];
      pfVar5[(uint)bVar9 * -2 + 1] = afStackY_1818[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
      (pfVar5 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (afStackY_1818 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
      local_8 = local_8 + 1;
      iVar2 = iVar2 + 1;
    }
    else {
      *(int *)(param_1 + 100) = *(int *)(param_1 + 100) + -1;
      puVar3 = (undefined4 *)(*(int *)(param_1 + 0x34) + *(int *)(param_1 + 100) * 0x2c);
      puVar7 = (undefined4 *)(*(int *)(param_1 + 0x34) + iVar2 * 0x2c);
      for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar7 = *puVar3;
        puVar3 = puVar3 + (uint)bVar9 * -2 + 1;
        puVar7 = puVar7 + (uint)bVar9 * -2 + 1;
      }
    }
  }
  if (*(char *)(param_1 + 0x78) == '\0') {
    if (*(int *)(param_1 + 0x7c) == 0) {
      pfVar4 = (float *)(PTR_DAT_008c3f90 + (uint)bVar9 * -8 + 4);
      local_2c = *(float *)PTR_DAT_008c3f90;
      afStackY_1818[(uint)bVar9 * -2 + 0x5fc] = *pfVar4;
      afStackY_1818[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5fd] = pfVar4[(uint)bVar9 * -2 + 1];
      (afStackY_1818 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5fd)[(uint)bVar9 * -2 + 1] =
           (pfVar4 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    }
    else {
      FUN_0087d3d4(*(int *)(param_1 + 0x7c),&stack0xffffffd4);
    }
    *(float *)(param_1 + 0x60) = (float)param_7 / param_6 + *(float *)(param_1 + 0x60);
    if ((*(char *)(param_1 + 0x7a) == '\0') || (_DAT_00893b44 < *(float *)(param_1 + 0x60))) {
      fVar12 = in_ST6;
      FUN_00861830();
      local_c = (float)in_ST0;
      do {
        if (*(int *)(param_1 + 0x44) <= *(int *)(param_1 + 100)) break;
        fVar10 = fVar12;
        FUN_00803198();
        fVar15 = (float)((in_ST1 * (float10)_DAT_00893b48 - (float10)_DAT_00893b44) *
                        (float10)*(float *)(param_1 + 0x74));
        in_ST1 = in_ST6;
        fVar11 = fVar10;
        FUN_00803198();
        fVar14 = (float)((in_ST2 * (float10)_DAT_00893b48 - (float10)_DAT_00893b44) *
                        (float10)*(float *)(param_1 + 0x74));
        in_ST2 = fVar12;
        fVar13 = fVar11;
        FUN_00803198();
        FUN_0085f9c4(&stack0xffffffe4,extraout_EDX,extraout_ECX,0,
                     (float)((in_ST3 * (float10)_DAT_00893b48 - (float10)_DAT_00893b44) *
                             (float10)*(float *)(param_1 + 0x74) +
                            (float10)*(float *)(param_1 + 0x58)),fVar14,fVar15);
        in_ST3 = fVar10;
        FUN_00803198();
        in_ST6 = fVar13;
        fVar12 = fVar13;
        FUN_00860744(&stack0xffffffe4,extraout_EDX_00,extraout_ECX_00,
                     (float)(_DAT_00893b4c * in_ST4 * (float10)_DAT_00893b48));
        FUN_0085fb00(&stack0xffffffe4,&stack0xffffffd4);
        pfVar4 = (float *)(*(int *)(param_1 + 0x34) + *(int *)(param_1 + 100) * 0x2c);
        pfVar5 = pfVar4 + (uint)bVar9 * -2 + 1;
        *pfVar4 = local_1c;
        *pfVar5 = afStackY_1818[(uint)bVar9 * -2 + 0x600];
        pfVar5[(uint)bVar9 * -2 + 1] = afStackY_1818[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x601];
        (pfVar5 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
             (afStackY_1818 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x601)[(uint)bVar9 * -2 + 1];
        pfVar8 = pfVar4 + (uint)bVar9 * -2 + 5;
        pfVar5 = (float *)(*(int *)(param_1 + 0x3c) + 0x1c + (uint)bVar9 * -8);
        pfVar4[4] = *(float *)(*(int *)(param_1 + 0x3c) + 0x18);
        pfVar6 = pfVar5 + (uint)bVar9 * -2 + 1;
        *pfVar8 = *pfVar5;
        pfVar8[(uint)bVar9 * -2 + 1] = *pfVar6;
        (pfVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] = pfVar6[(uint)bVar9 * -2 + 1];
        in_ST4 = fVar11;
        FUN_00803198();
        pfVar4[9] = (float)((in_ST5 * (float10)_DAT_00893b58 + (float10)_DAT_00893b58) *
                           (float10)param_5);
        pfVar4[10] = pfVar4[9];
        pfVar4[8] = param_4;
        *(int *)(param_1 + 100) = *(int *)(param_1 + 100) + 1;
        in_ST5 = fVar13;
      } while (*(char *)(param_1 + 0x7a) == '\0');
      *(float *)(param_1 + 0x60) = local_c;
    }
  }
  return;
}

