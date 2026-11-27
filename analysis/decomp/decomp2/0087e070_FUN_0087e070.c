// 0087e070 FUN_0087e070 size=517

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0087e070(int *param_1,int param_2)

{
  float *pfVar1;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  float local_28 [4];
  float local_18 [4];
  int *local_8;
  
  puStack_30 = (undefined1 *)(local_18 + 5);
  if ((char)param_1[0x1d] != '\0') {
    return;
  }
  *(undefined1 *)(param_1 + 0x1d) = 1;
  puStack_34 = &LAB_0087e270;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = param_1;
  if (param_2 == param_1[0x12]) {
    puStack_30 = (undefined1 *)(local_18 + 5);
    FUN_0086cb94();
    if (in_ST0 == (float10)_DAT_0087e27c) {
      FUN_0086ccd4(local_8[0x12],(undefined4 *)PTR_DAT_008c3bf8);
    }
    FUN_0086cb7c((int *)local_8[0x12]);
    FUN_0085fe7c((float *)(local_8[0x12] + 0x18),(float *)(local_8[0x13] + 0x18),local_18);
    FUN_008601f4();
    if (in_ST1 < _DAT_0087e280) {
      FUN_0085fe7c((float *)PTR_DAT_008c3bf8,(float *)(local_8[0x13] + 0x18),local_18);
      FUN_008601f4();
      if (in_ST2 < _DAT_0087e280) {
        FUN_0085fe7c((float *)PTR_DAT_008c3d50,(float *)(local_8[0x13] + 0x18),local_18);
      }
    }
    FUN_0085fe7c(local_18,(float *)(local_8[0x12] + 0x18),local_28);
    FUN_0086ccd4(local_8[0x13],local_28);
    FUN_0086cb7c((int *)local_8[0x13]);
    pfVar1 = (float *)puStack_30;
  }
  else {
    pfVar1 = local_18 + 5;
    if (param_2 == param_1[0x13]) {
      FUN_0086cb94();
      if (in_ST0 == (float10)_DAT_0087e27c) {
        FUN_0086ccd4(local_8[0x13],(undefined4 *)PTR_DAT_008c3ccc);
      }
      FUN_0086cb7c((int *)local_8[0x13]);
      FUN_0085fe7c((float *)(local_8[0x12] + 0x18),(float *)(local_8[0x13] + 0x18),local_18);
      FUN_008601f4();
      if (in_ST1 < _DAT_0087e280) {
        FUN_0085fe7c((float *)PTR_DAT_008c3bf8,(float *)(local_8[0x13] + 0x18),local_18);
        FUN_008601f4();
        if (in_ST2 < _DAT_0087e280) {
          FUN_0085fe7c((float *)PTR_DAT_008c3d50,(float *)(local_8[0x13] + 0x18),local_18);
        }
      }
      FUN_0085fe7c((float *)(local_8[0x13] + 0x18),local_18,local_28);
      FUN_0086ccd4(local_8[0x12],local_28);
      FUN_0086cb7c((int *)local_8[0x12]);
      pfVar1 = (float *)puStack_30;
    }
  }
  puStack_30 = (undefined1 *)pfVar1;
  FUN_0087e008(local_8);
  *in_FS_OFFSET = uStack_38;
  *(undefined1 *)(local_8 + 0x1d) = 0;
  return;
}

