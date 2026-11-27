// 0089f130 FUN_0089f130 size=668

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089f130(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  int local_c;
  
  DAT_009054b4 = 0;
  for (iVar1 = *(int *)(DAT_009054b0 + 4); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    if (*(char *)(iVar1 + 0x30) != '\0') {
      local_c = -1;
      if (((((*(int *)(iVar1 + 8) < DAT_009054bc) &&
            ((double)DAT_009054bc <
             (double)*(int *)(iVar1 + 8) +
             (double)*(int *)(iVar1 + 0x18) * *(double *)(iVar1 + 0x28))) &&
           (*(int *)(iVar1 + 0xc) < DAT_009054c0)) &&
          ((double)DAT_009054c0 <
           (double)*(int *)(iVar1 + 0xc) +
           (double)*(int *)(iVar1 + 0x1c) * *(double *)(iVar1 + 0x28))) &&
         ((*(int *)(DAT_009054b0 + 0x10) == 1 ||
          ((*(int *)(DAT_009054b0 + 0x10) == 2 && (*(int *)(iVar1 + 0x34) == 2)))))) {
        local_c = 1;
        DAT_009054b4 = *(undefined4 *)(iVar1 + 0x20);
      }
      if (local_c == 1) {
        FUN_00888cbc(*(int **)(iVar1 + 0x38),iVar1,param_3,
                     (float)((_DAT_0089f3cc * (float10)_DAT_008c8a44 + (float10)_DAT_0089f3d8) *
                            (float10)*(float *)(*(int *)(iVar1 + 0x38) + 0x98)));
        FUN_00888ce4(*(int **)(iVar1 + 0x38),extraout_EDX,extraout_ECX,
                     (float)((_DAT_0089f3cc * (float10)_DAT_008c8a44 + (float10)_DAT_0089f3d8) *
                            (float10)*(float *)(*(int *)(iVar1 + 0x38) + 0x9c)));
        param_3 = extraout_ECX_00;
        if (_DAT_0089f3dc * (float10)*(int *)(iVar1 + 0x10) * (float10)*(double *)(iVar1 + 0x28) <
            (float10)*(float *)(*(int *)(iVar1 + 0x38) + 0x98)) {
          FUN_00888cbc(*(int **)(iVar1 + 0x38),extraout_EDX_00,extraout_ECX_00,
                       (float)(_DAT_0089f3dc *
                              (float10)*(int *)(iVar1 + 0x10) * (float10)*(double *)(iVar1 + 0x28)))
          ;
          FUN_00888ce4(*(int **)(iVar1 + 0x38),extraout_EDX_01,extraout_ECX_01,
                       (float)(_DAT_0089f3dc *
                              (float10)*(int *)(iVar1 + 0x14) * (float10)*(double *)(iVar1 + 0x28)))
          ;
          param_3 = extraout_ECX_02;
        }
      }
      else if ((double)*(int *)(iVar1 + 0x10) * *(double *)(iVar1 + 0x28) <
               (double)*(float *)(*(int *)(iVar1 + 0x38) + 0x98)) {
        FUN_00888cbc(*(int **)(iVar1 + 0x38),iVar1,param_3,
                     (float)(((float10)_DAT_0089f3d8 - _DAT_0089f3cc * (float10)_DAT_008c8a44) *
                            (float10)*(float *)(*(int *)(iVar1 + 0x38) + 0x98)));
        FUN_00888ce4(*(int **)(iVar1 + 0x38),extraout_EDX_02,extraout_ECX_03,
                     (float)(((float10)_DAT_0089f3d8 - _DAT_0089f3cc * (float10)_DAT_008c8a44) *
                            (float10)*(float *)(*(int *)(iVar1 + 0x38) + 0x9c)));
        param_3 = extraout_ECX_04;
        if ((double)*(float *)(*(int *)(iVar1 + 0x38) + 0x98) <
            (double)*(int *)(iVar1 + 0x10) * *(double *)(iVar1 + 0x28)) {
          FUN_00888cbc(*(int **)(iVar1 + 0x38),extraout_EDX_03,extraout_ECX_04,
                       (float)*(int *)(iVar1 + 0x10) * (float)*(double *)(iVar1 + 0x28));
          FUN_00888ce4(*(int **)(iVar1 + 0x38),extraout_EDX_04,extraout_ECX_05,
                       (float)*(int *)(iVar1 + 0x14) * (float)*(double *)(iVar1 + 0x28));
          param_3 = extraout_ECX_06;
        }
      }
    }
  }
  return;
}

