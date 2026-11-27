// 00878914 FUN_00878914 size=99

void FUN_00878914(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte bVar5;
  undefined4 auStack_4c [16];
  
  bVar5 = 0;
  cVar1 = FUN_0086cba8(*(int *)(param_1 + 0x1c),(int *)PTR_DAT_008c3be4);
  if (cVar1 != '\0') {
    cVar1 = FUN_0086cba8(*(int *)(param_1 + 0x20),(int *)PTR_DAT_008c3f3c);
    if (cVar1 != '\0') {
      *(undefined1 *)(param_1 + 0x24) = 1;
      goto LAB_00878969;
    }
  }
  *(undefined1 *)(param_1 + 0x24) = 0;
  FUN_008607b8((undefined4 *)(*(int *)(param_1 + 0x20) + 0x18),
               (undefined4 *)(*(int *)(param_1 + 0x1c) + 0x18),auStack_4c);
  puVar3 = auStack_4c;
  puVar4 = (undefined4 *)(param_1 + 0x28);
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
    puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
  }
LAB_00878969:
  FUN_008784f4(param_1);
  return;
}

