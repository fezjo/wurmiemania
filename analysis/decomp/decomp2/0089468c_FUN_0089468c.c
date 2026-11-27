// 0089468c FUN_0089468c size=515

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089468c(int param_1,char param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6,undefined1 param_7,uint *param_8,undefined4 param_9,
                 undefined4 param_10,undefined4 param_11)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 in_stack_ffffffd8;
  undefined4 in_stack_ffffffdc;
  
  if (param_2 != '\0') {
    puStack_2c = (undefined1 *)0x8946a1;
    param_1 = FUN_00803ee8(param_1,param_2,param_3,in_stack_ffffffd8,in_stack_ffffffdc);
    param_3 = extraout_ECX;
  }
  puStack_2c = (undefined1 *)0x8946b0;
  FUN_00804de4((int)param_8);
  puStack_30 = &LAB_0089488f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  *(undefined4 *)(param_1 + 4) = param_3;
  *(undefined4 *)(param_1 + 8) = param_11;
  *(undefined4 *)(param_1 + 0xc) = param_10;
  *(undefined4 *)(param_1 + 0x20) = param_9;
  *(undefined1 *)(param_1 + 0x30) = param_7;
  *(undefined4 *)(param_1 + 0x28) = param_5;
  *(undefined4 *)(param_1 + 0x2c) = param_6;
  *(undefined4 *)(param_1 + 0x34) = param_4;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  uVar1 = FUN_00803d80(*(int **)(*(int *)PTR_DAT_008c4040 + 0x310),PTR_PTR_0088e490,extraout_ECX_00)
  ;
  *(undefined4 *)(param_1 + 0x38) = uVar1;
  FUN_008777fc(*(int *)(*(int *)(param_1 + 0x38) + 0x90),
               *(undefined4 *)(*(int *)PTR_DAT_008c4040 + 0x32c));
  FUN_0087783c(*(int *)(*(int *)(param_1 + 0x38) + 0x90),param_8);
  iVar2 = FUN_0081a0a0(*(int *)(*(int *)(*(int *)PTR_DAT_008c4040 + 0x32c) + 0x34));
  if (0 < iVar2) {
    unaff_EDI = -1;
    do {
      unaff_EDI = unaff_EDI + 1;
      iVar2 = FUN_0081a0a0(*(int *)(*(int *)(*(int *)PTR_DAT_008c4040 + 0x32c) + 0x34));
      uVar3 = unaff_EDI == iVar2 + -1;
      if ((bool)uVar3) break;
      iVar2 = FUN_00878b38(*(int *)(*(int *)(*(int *)PTR_DAT_008c4040 + 0x32c) + 0x34),unaff_EDI);
      FUN_00804d40(*(uint **)(iVar2 + 0x10),param_8);
    } while (!(bool)uVar3);
  }
  FUN_008945d0((undefined4 *)(param_1 + 0x1c),(undefined4 *)(param_1 + 0x18),param_8);
  iVar2 = FUN_00878b38(*(int *)(*(int *)(*(int *)PTR_DAT_008c4040 + 0x32c) + 0x34),unaff_EDI);
  iVar2 = FUN_008777a4(*(int *)(iVar2 + 0x18));
  uVar1 = (**(code **)(**(int **)(iVar2 + 0x24) + 0x18))();
  *(undefined4 *)(param_1 + 0x10) = uVar1;
  iVar2 = FUN_00878b38(*(int *)(*(int *)(*(int *)PTR_DAT_008c4040 + 0x32c) + 0x34),unaff_EDI);
  iVar2 = FUN_008777a4(*(int *)(iVar2 + 0x18));
  iVar2 = (**(code **)(**(int **)(iVar2 + 0x24) + 0x14))();
  *(int *)(param_1 + 0x14) = iVar2;
  FUN_00888ce4(*(int **)(param_1 + 0x38),extraout_EDX,extraout_ECX_01,
               (float)iVar2 * (float)(double)CONCAT44(param_6,param_5));
  FUN_00888cbc(*(int **)(param_1 + 0x38),extraout_EDX_00,extraout_ECX_02,
               (float)*(int *)(param_1 + 0x10) * (float)(double)CONCAT44(param_6,param_5));
  FUN_0086cdb8(*(int **)(*(int *)(param_1 + 0x38) + 0x44),0,extraout_ECX_03,
               (int)(*(float *)(*(int *)(param_1 + 0x38) + 0x98) / _DAT_008948b8 +
                    (float)*(int *)(param_1 + 8)));
  FUN_0086cdb8(*(int **)(*(int *)(param_1 + 0x38) + 0x44),1,extraout_ECX_04,
               (int)(*(float *)(*(int *)(param_1 + 0x38) + 0x9c) / _DAT_008948b8 +
                    (float)*(int *)(param_1 + 0xc)));
  (**(code **)(**(int **)(param_1 + 0x38) + 0x3c))(*(int **)(param_1 + 0x38),1);
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00894896;
  puStack_30 = (undefined1 *)0x89488e;
  FUN_00804934((int *)&param_8);
  return;
}

