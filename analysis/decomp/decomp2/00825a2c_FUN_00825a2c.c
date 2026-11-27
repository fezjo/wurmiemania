// 00825a2c FUN_00825a2c size=37

void FUN_00825a2c(int param_1)

{
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c58c0);
  *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + 1;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c58c0);
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x38));
  return;
}

