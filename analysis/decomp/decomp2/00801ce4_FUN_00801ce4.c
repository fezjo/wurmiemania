// 00801ce4 FUN_00801ce4 size=34

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00801ce4(int param_1)

{
  _DAT_008c55b0 = _DAT_008c55b0 + 1;
  _DAT_008c55b4 = _DAT_008c55b4 + ((*(uint *)(param_1 + -4) & 0x7ffffffc) - 4);
  FUN_008022f8(param_1);
  return;
}

