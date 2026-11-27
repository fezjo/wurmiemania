// 00825b84 FUN_00825b84 size=76

void FUN_00825b84(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c58c0);
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  if (*(int *)(param_1 + 0x50) == 0) {
    FUN_00825a2c(param_1);
  }
  *in_FS_OFFSET = uStackY_18;
  uStackY_18 = 0x825bcf;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c58c0);
  return;
}

