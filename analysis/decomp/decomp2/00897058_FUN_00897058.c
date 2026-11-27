// 00897058 FUN_00897058 size=655

int * FUN_00897058(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  int *extraout_ECX_14;
  int *piVar3;
  char extraout_DL;
  char cVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  uint local_10;
  
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    cVar4 = extraout_DL;
  }
  iVar1 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,param_3);
  param_1[0x79] = iVar1;
  iVar1 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,extraout_ECX_00);
  param_1[0x1d] = iVar1;
  iVar1 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,extraout_ECX_01);
  param_1[0x485] = iVar1;
  FUN_0086cdb8(*(int **)(param_1[0x485] + 0x44),0,extraout_ECX_02,0);
  FUN_0086cdb8(*(int **)(param_1[0x485] + 0x44),1,extraout_ECX_03,0);
  FUN_0086cdb8(*(int **)(param_1[0x485] + 0x44),2,extraout_ECX_04,0);
  FUN_00888cbc((int *)param_1[0x485],extraout_EDX,extraout_ECX_05,0.0);
  FUN_00888ce4((int *)param_1[0x485],extraout_EDX_00,extraout_ECX_06,0.0);
  iVar1 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,extraout_ECX_07);
  param_1[0x486] = iVar1;
  FUN_0086cdb8(*(int **)(param_1[0x486] + 0x44),0,extraout_ECX_08,0);
  FUN_0086cdb8(*(int **)(param_1[0x486] + 0x44),1,extraout_ECX_09,0);
  FUN_0086cdb8(*(int **)(param_1[0x486] + 0x44),2,extraout_ECX_10,0);
  FUN_00888cbc((int *)param_1[0x486],extraout_EDX_01,extraout_ECX_11,0.0);
  FUN_00888ce4((int *)param_1[0x486],extraout_EDX_02,extraout_ECX_12,0.0);
  iVar1 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,extraout_ECX_13);
  param_1[0x3b6] = iVar1;
  local_10 = 0;
  piVar3 = extraout_ECX_14;
  do {
    uVar2 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,piVar3);
    uVar5 = local_10;
    if (6 < local_10) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar5 = extraout_EDX_03;
    }
    param_1[uVar5 + 0x29] = uVar2;
    local_10 = local_10 + 1;
    piVar3 = param_1;
  } while (local_10 != 7);
  local_10 = 0;
  do {
    uVar2 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,param_1);
    uVar5 = local_10;
    if (3 < local_10) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar5 = extraout_EDX_04;
    }
    param_1[uVar5 + 0x5f] = uVar2;
    local_10 = local_10 + 1;
  } while (local_10 != 4);
  local_10 = 0;
  do {
    uVar2 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,param_1);
    uVar5 = local_10;
    if (0x40 < local_10) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar5 = extraout_EDX_05;
    }
    param_1[uVar5 + 0xb5] = uVar2;
    local_10 = local_10 + 1;
  } while (local_10 != 0x41);
  iVar1 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,param_1);
  param_1[0x47c] = iVar1;
  if (cVar4 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffdc;
  }
  return param_1;
}

