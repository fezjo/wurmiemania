// 00874408 FUN_00874408 size=125

void FUN_00874408(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  
  bVar6 = 0;
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00873450);
    if ((char)uVar1 != '\0') {
      puVar4 = (undefined4 *)(param_1[6] + 0x1c + (uint)bVar6 * -8);
      puVar2 = (undefined4 *)(param_2[6] + 0x1c + (uint)bVar6 * -8);
      *(undefined4 *)(param_1[6] + 0x18) = *(undefined4 *)(param_2[6] + 0x18);
      puVar5 = puVar4 + (uint)bVar6 * -2 + 1;
      puVar3 = puVar2 + (uint)bVar6 * -2 + 1;
      *puVar4 = *puVar2;
      *puVar5 = *puVar3;
      puVar5[(uint)bVar6 * -2 + 1] = puVar3[(uint)bVar6 * -2 + 1];
      puVar4 = (undefined4 *)(param_1[7] + 0x1c + (uint)bVar6 * -8);
      puVar2 = (undefined4 *)(param_2[7] + 0x1c + (uint)bVar6 * -8);
      *(undefined4 *)(param_1[7] + 0x18) = *(undefined4 *)(param_2[7] + 0x18);
      puVar5 = puVar4 + (uint)bVar6 * -2 + 1;
      puVar3 = puVar2 + (uint)bVar6 * -2 + 1;
      *puVar4 = *puVar2;
      *puVar5 = *puVar3;
      puVar5[(uint)bVar6 * -2 + 1] = puVar3[(uint)bVar6 * -2 + 1];
      puVar4 = (undefined4 *)(param_1[8] + 0x1c + (uint)bVar6 * -8);
      puVar2 = (undefined4 *)(param_2[8] + 0x1c + (uint)bVar6 * -8);
      *(undefined4 *)(param_1[8] + 0x18) = *(undefined4 *)(param_2[8] + 0x18);
      puVar5 = puVar4 + (uint)bVar6 * -2 + 1;
      puVar3 = puVar2 + (uint)bVar6 * -2 + 1;
      *puVar4 = *puVar2;
      *puVar5 = *puVar3;
      puVar5[(uint)bVar6 * -2 + 1] = puVar3[(uint)bVar6 * -2 + 1];
      *(undefined1 *)((int)param_1 + 0x29) = *(undefined1 *)((int)param_2 + 0x29);
      *(char *)(param_1 + 10) = (char)param_2[10];
      puVar4 = (undefined4 *)(param_1[9] + 0x1c + (uint)bVar6 * -8);
      puVar2 = (undefined4 *)(param_2[9] + 0x1c + (uint)bVar6 * -8);
      *(undefined4 *)(param_1[9] + 0x18) = *(undefined4 *)(param_2[9] + 0x18);
      puVar5 = puVar4 + (uint)bVar6 * -2 + 1;
      puVar3 = puVar2 + (uint)bVar6 * -2 + 1;
      *puVar4 = *puVar2;
      *puVar5 = *puVar3;
      puVar5[(uint)bVar6 * -2 + 1] = puVar3[(uint)bVar6 * -2 + 1];
      (**(code **)(*param_1 + 0x10))(param_1,param_1);
    }
  }
  return;
}

