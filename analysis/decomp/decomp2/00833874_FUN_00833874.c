// 00833874 FUN_00833874 size=10

uint FUN_00833874(int param_1)

{
  return CONCAT31((int3)((uint)param_1 >> 8),(*(byte *)(param_1 + 0x50) & 0x40) != 0) ^ 1;
}

