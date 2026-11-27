// 00894a58 FUN_00894a58 size=284

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00894a58(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6,undefined1 param_7,uint *param_8,undefined4 param_9,int param_10
                 ,int param_11)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x894a70;
  FUN_00804de4((int)param_8);
  puStack_20 = &LAB_00894b74;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar1 = FUN_0089468c((int)PTR_DAT_00894520,'\x01',0,param_4,param_5,param_6,param_7,param_8,
                       param_9,param_3,param_2);
  FUN_00888cbc(*(int **)(iVar1 + 0x38),extraout_EDX,extraout_ECX,(float)param_11);
  FUN_00888ce4(*(int **)(iVar1 + 0x38),extraout_EDX_00,extraout_ECX_00,(float)param_10);
  FUN_0086cdb8(*(int **)(*(int *)(iVar1 + 0x38) + 0x44),0,extraout_ECX_01,
               (int)(*(float *)(*(int *)(iVar1 + 0x38) + 0x98) / _DAT_00894b84 + (float)param_2));
  FUN_0086cdb8(*(int **)(*(int *)(iVar1 + 0x38) + 0x44),1,extraout_ECX_02,
               (int)(*(float *)(*(int *)(iVar1 + 0x38) + 0x9c) / _DAT_00894b84 + (float)param_3));
  if (*(int *)(param_1 + 4) == 0) {
    *(int *)(param_1 + 4) = iVar1;
  }
  else {
    *(int *)(*(int *)(param_1 + 8) + 4) = iVar1;
  }
  *(int *)(param_1 + 8) = iVar1;
  *(int *)PTR_DAT_008c4078 = param_2;
  *(int *)PTR_DAT_008c3fcc = param_3;
  *(int *)PTR_DAT_008c3f60 = param_11;
  *(int *)PTR_DAT_008c3f54 = param_10;
  *PTR_DAT_008c4028 = 1;
  *in_FS_OFFSET = param_4;
  FUN_00804934((int *)&param_8);
  return;
}

