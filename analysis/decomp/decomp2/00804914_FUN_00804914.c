// 00804914 FUN_00804914 size=31

void FUN_00804914(undefined4 param_1)

{
  if (DAT_008c5020 == (code *)0x0) {
    FUN_00802898(CONCAT31((int3)((uint)param_1 >> 8),0x15));
    return;
  }
  (*DAT_008c5020)();
  return;
}

