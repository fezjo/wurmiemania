// 0080317c FUN_0080317c size=26

undefined4 FUN_0080317c(uint param_1)

{
  DAT_008c2008 = DAT_008c2008 * 0x8088405 + 1;
  return (int)((ulonglong)param_1 * (ulonglong)DAT_008c2008 >> 0x20);
}

