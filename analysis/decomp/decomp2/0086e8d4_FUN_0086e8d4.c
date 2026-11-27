// 0086e8d4 FUN_0086e8d4 size=163

void FUN_0086e8d4(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  code *apcStackY_17f8 [1521];
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  code *local_14;
  undefined4 local_10;
  code *apcStack_c [2];
  
  bVar5 = 0;
  puStack_28 = (undefined1 *)0x86e8e7;
  FUN_0086e6ec(param_1);
  puStack_2c = &LAB_0086e977;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
  puStack_28 = (undefined1 *)(apcStackY_17f8 + 0x5fd);
  if (*(int *)(param_1 + 0x10) == 0) {
    while (iVar3 = FUN_00805a60(*(int *)(param_1 + 0xc)), 0 < iVar3) {
      iVar3 = FUN_00805a68(*(int *)(param_1 + 0xc));
      puVar1 = (undefined4 *)(*(int *)(param_1 + 0xc) + iVar3 * 0x10);
      puVar4 = puVar1 + (uint)bVar5 * -2 + 1;
      uVar2 = *puVar1;
      apcStackY_17f8[(uint)bVar5 * -2 + 0x5f8] = (code *)*puVar4;
      apcStackY_17f8[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9] =
           (code *)puVar4[(uint)bVar5 * -2 + 1];
      (apcStackY_17f8 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1] =
           (code *)(puVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
      iVar3 = FUN_00805a60(*(int *)(param_1 + 0xc));
      FUN_00805c1c((int *)(param_1 + 0xc),(int)PTR_DAT_0086d690,1,iVar3 + -1);
      (*local_14)(local_10,uVar2);
    }
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0086e97e;
  puStack_2c = (undefined1 *)0x86e976;
  FUN_0086e6f8(param_1);
  return;
}

