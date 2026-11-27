// 0085db2c FUN_0085db2c size=128

undefined4 FUN_0085db2c(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  int in_stack_00000004;
  int in_stack_00000008;
  
  bVar6 = 0;
  uVar2 = FUN_00808960((int *)(in_stack_00000004 + 4),(int *)PTR_DAT_008c3f0c,0x10);
  if (((char)uVar2 == '\0') &&
     (*(uint *)(in_stack_00000004 + 0x14) < *(uint *)(in_stack_00000008 + 0x18))) {
    puVar4 = (undefined4 *)(in_stack_00000008 + 0x1024 + *(int *)(in_stack_00000008 + 0x1c) * 0x10);
    puVar5 = puVar4 + (uint)bVar6 * -2 + 1;
    puVar3 = (undefined4 *)(in_stack_00000004 + 8 + (uint)bVar6 * -8);
    *puVar4 = *(undefined4 *)(in_stack_00000004 + 4);
    puVar4 = puVar3 + (uint)bVar6 * -2 + 1;
    *puVar5 = *puVar3;
    puVar5[(uint)bVar6 * -2 + 1] = *puVar4;
    (puVar5 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1] = puVar4[(uint)bVar6 * -2 + 1];
    piVar1 = (int *)(in_stack_00000008 + 0x24 + *(int *)(in_stack_00000008 + 0x1c) * 0x10);
    *piVar1 = in_stack_00000008 + 0x1024 + *(int *)(in_stack_00000008 + 0x1c) * 0x10;
    piVar1[1] = *(int *)(in_stack_00000004 + 0x14);
    piVar1[2] = *(int *)(in_stack_00000004 + 0x18);
    piVar1[3] = 0;
    *(int *)(in_stack_00000008 + 0x1c) = *(int *)(in_stack_00000008 + 0x1c) + 1;
  }
  return 1;
}

