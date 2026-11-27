// 0080daf8 FUN_0080daf8 size=24

uint FUN_0080daf8(void)

{
  DWORD DVar1;
  byte local_6;
  byte bStack_5;
  
  DVar1 = GetCurrentThreadId();
  local_6 = (byte)(DVar1 & 0xffff);
  bStack_5 = (byte)((DVar1 & 0xffff) >> 8);
  return CONCAT31((int3)(DVar1 >> 8),local_6 ^ bStack_5) & 0xffffff0f;
}

