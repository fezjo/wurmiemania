// 008095b8 FUN_008095b8 size=33

void FUN_008095b8(undefined4 param_1)

{
  if (*(int *)PTR_DAT_008c40a8 == 0) {
    FUN_00802898(CONCAT31((int3)((uint)param_1 >> 8),0x10));
    return;
  }
  (**(code **)PTR_DAT_008c40a8)();
  return;
}

