// 00877404 FUN_00877404 size=101

void FUN_00877404(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte bVar5;
  undefined4 auStack_4c [16];
  
  bVar5 = 0;
  cVar1 = FUN_0086cba8(*(int *)(param_1 + 0x14),(int *)PTR_DAT_008c3be4);
  if (cVar1 != '\0') {
    cVar1 = FUN_0086cba8(*(int *)(param_1 + 0x18),(int *)PTR_DAT_008c3f3c);
    if (cVar1 != '\0') {
      *(undefined1 *)(param_1 + 0x1c) = 1;
      goto LAB_00877459;
    }
  }
  *(undefined1 *)(param_1 + 0x1c) = 0;
  FUN_008607b8((undefined4 *)(*(int *)(param_1 + 0x18) + 0x18),
               (undefined4 *)(*(int *)(param_1 + 0x14) + 0x18),auStack_4c);
  puVar3 = auStack_4c;
  puVar4 = (undefined4 *)(param_1 + 0x20);
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
    puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
  }
LAB_00877459:
  FUN_00877210(param_1);
  return;
}

