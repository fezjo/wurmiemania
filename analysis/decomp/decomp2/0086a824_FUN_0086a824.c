// 0086a824 FUN_0086a824 size=56

int FUN_0086a824(int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte bVar5;
  
  bVar5 = 0;
  iVar2 = param_1[2];
  if (iVar2 == param_1[3]) {
    (**(code **)(*param_1 + 0x1c))(param_1,param_1[3] + param_1[4]);
  }
  puVar1 = (undefined4 *)(param_1[9] + iVar2 * 0x10);
  puVar4 = puVar1 + (uint)bVar5 * -2 + 1;
  puVar3 = param_2 + (uint)bVar5 * -2 + 1;
  *puVar1 = *param_2;
  *puVar4 = *puVar3;
  puVar4[(uint)bVar5 * -2 + 1] = puVar3[(uint)bVar5 * -2 + 1];
  (puVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
       (puVar3 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
  param_1[2] = param_1[2] + 1;
  return iVar2;
}

