// 0086ca54 FUN_0086ca54 size=57

void FUN_0086ca54(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  byte bVar4;
  
  bVar4 = 0;
  *(undefined4 *)(param_1 + 0x18) = *param_2;
  *(undefined4 *)(param_1 + 0x1c) = param_2[1];
  *(undefined4 *)(param_1 + 0x20) = param_2[2];
  *(undefined4 *)(param_1 + 0x24) = param_2[3];
  if (DAT_008c3538 != '\0') {
    if (*(int *)(param_1 + 0x2c) == 0) {
      iVar1 = FUN_0080273c(0x10);
      *(int *)(param_1 + 0x2c) = iVar1;
    }
    puVar3 = *(undefined4 **)(param_1 + 0x2c) + (uint)bVar4 * -2 + 1;
    puVar2 = param_2 + (uint)bVar4 * -2 + 1;
    **(undefined4 **)(param_1 + 0x2c) = *param_2;
    *puVar3 = *puVar2;
    puVar3[(uint)bVar4 * -2 + 1] = puVar2[(uint)bVar4 * -2 + 1];
    (puVar3 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1] =
         (puVar2 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1];
  }
  return;
}

