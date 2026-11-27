// 0089079c FUN_0089079c size=53

int FUN_0089079c(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  
  bVar6 = 0;
  iVar1 = FUN_00867a84(param_1,param_2);
  if (iVar1 != 0) {
    puVar4 = (undefined4 *)(iVar1 + 0x14 + (uint)bVar6 * -8);
    puVar2 = param_1 + (uint)bVar6 * -2 + 5;
    *(undefined4 *)(iVar1 + 0x10) = param_1[4];
    puVar5 = puVar4 + (uint)bVar6 * -2 + 1;
    puVar3 = puVar2 + (uint)bVar6 * -2 + 1;
    *puVar4 = *puVar2;
    *puVar5 = *puVar3;
    puVar5[(uint)bVar6 * -2 + 1] = puVar3[(uint)bVar6 * -2 + 1];
    *(undefined2 *)(puVar5 + (uint)bVar6 * -2 + 1 + (uint)bVar6 * -2 + 1) =
         *(undefined2 *)(puVar3 + (uint)bVar6 * -2 + 1 + (uint)bVar6 * -2 + 1);
    FUN_00804988((int *)(iVar1 + 0x28),(undefined4 *)param_1[10]);
  }
  return iVar1;
}

