// 00890644 FUN_00890644 size=17

uint FUN_00890644(int param_1)

{
  return (uint)(*(int *)(param_1 + 8) * *(int *)(param_1 + 0x10) * *(int *)(param_1 + 0xc)) >> 3;
}

