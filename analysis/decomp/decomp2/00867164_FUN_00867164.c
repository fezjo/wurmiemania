// 00867164 FUN_00867164 size=487

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00867164(float *param_1,int param_2,int param_3,int param_4,int param_5)

{
  undefined1 *puVar1;
  float *pfVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 *local_1c;
  float *local_18;
  float *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = (float *)0x0;
  local_18 = (float *)0x0;
  local_1c = (undefined4 *)0x0;
  puStack_34 = &LAB_0086734b;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  iVar3 = param_3 + -1;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  if (param_2 + 1 < 1) {
    FUN_00804914("Assertion failure");
    puVar1 = puStack_30;
  }
  puStack_30 = puVar1;
  FUN_00805c1c((int *)&local_18,(int)PTR_DAT_00867144,1,local_10);
  FUN_00805c1c((int *)&local_1c,(int)PTR_DAT_00867144,1,iVar3);
  *local_18 = 1.4142135;
  *local_1c = 0x3f3504f4;
  iVar5 = 1;
  iVar4 = param_3 + -2;
  if (0 < iVar4) {
    do {
      local_18[iVar5] =
           SQRT(_DAT_008673ac - (float)local_1c[iVar5 + -1] * (float)local_1c[iVar5 + -1]);
      local_1c[iVar5] = _DAT_008673b0 / local_18[iVar5];
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  local_18[iVar3] =
       SQRT(_DAT_008673b4 - (float)local_1c[param_3 + -2] * (float)local_1c[param_3 + -2]);
  FUN_00805c1c((int *)&local_14,(int)PTR_DAT_00867144,1,local_10);
  *local_14 = *local_8 / *local_18;
  iVar4 = 1;
  if (0 < iVar3) {
    iVar5 = iVar3;
    pfVar2 = local_8;
    do {
      pfVar2 = pfVar2 + 1;
      local_14[iVar4] =
           (*pfVar2 - local_14[iVar4 + -1] * (float)local_1c[iVar4 + -1]) / local_18[iVar4];
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  if (param_4 + 1 != local_10) {
    FUN_00804914("Assertion failure");
  }
  *(float *)(param_5 + iVar3 * 4) = local_14[iVar3] / local_18[iVar3];
  iVar3 = param_3 + -2;
  if (-iVar3 == 0 || 0 < iVar3) {
    iVar4 = -iVar3 + -1;
    pfVar2 = (float *)(param_5 + 4 + iVar3 * 4);
    do {
      pfVar2[-1] = (local_14[iVar3] - *pfVar2 * (float)local_1c[iVar3]) / local_18[iVar3];
      iVar3 = iVar3 + -1;
      pfVar2 = pfVar2 + -1;
      iVar4 = iVar4 + 1;
    } while (iVar4 != 0);
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00867352;
  puStack_34 = (undefined1 *)0x86734a;
  FUN_008053e8((int *)&local_1c,PTR_DAT_00867144,3);
  return;
}

