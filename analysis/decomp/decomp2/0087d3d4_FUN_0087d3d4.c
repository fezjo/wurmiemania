// 0087d3d4 FUN_0087d3d4 size=27

void FUN_0087d3d4(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte bVar5;
  
  bVar5 = 0;
  iVar1 = FUN_0087d250(param_1);
  puVar4 = param_2 + (uint)bVar5 * -2 + 1;
  puVar2 = (undefined4 *)(iVar1 + 0x34 + (uint)bVar5 * -8);
  *param_2 = *(undefined4 *)(iVar1 + 0x30);
  puVar3 = puVar2 + (uint)bVar5 * -2 + 1;
  *puVar4 = *puVar2;
  puVar4[(uint)bVar5 * -2 + 1] = *puVar3;
  (puVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] = puVar3[(uint)bVar5 * -2 + 1];
  return;
}

