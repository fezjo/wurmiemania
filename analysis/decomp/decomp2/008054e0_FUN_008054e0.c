// 008054e0 FUN_008054e0 size=24

void FUN_008054e0(undefined4 param_1)

{
  if (DAT_008c2018 == (code *)0x0) {
    FUN_00802898(CONCAT31((int3)((uint)param_1 >> 8),0x10));
    return;
  }
  (*DAT_008c2018)();
  return;
}

