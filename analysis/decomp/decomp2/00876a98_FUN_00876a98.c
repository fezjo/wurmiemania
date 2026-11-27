// 00876a98 FUN_00876a98 size=11

undefined4 FUN_00876a98(int param_1)

{
  return CONCAT31((int3)((uint)*(int *)(param_1 + 0x18) >> 8),
                  *(int *)(*(int *)(param_1 + 0x18) + 8) != 0);
}

