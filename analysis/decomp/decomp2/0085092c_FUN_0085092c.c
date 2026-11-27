// 0085092c FUN_0085092c size=69

byte FUN_0085092c(int param_1)

{
  byte bVar1;
  
  bVar1 = DAT_00850974;
  if ((*(byte *)(param_1 + 0x10) & 0x80) != 0) {
    bVar1 = DAT_00850974 | 1;
  }
  if ((*(byte *)(param_1 + 0x11) & 0x80) != 0) {
    bVar1 = bVar1 | 4;
  }
  if ((*(byte *)(param_1 + 0x12) & 0x80) != 0) {
    bVar1 = bVar1 | 2;
  }
  if ((*(byte *)(param_1 + 1) & 0x80) != 0) {
    bVar1 = bVar1 | 8;
  }
  if ((*(byte *)(param_1 + 2) & 0x80) != 0) {
    bVar1 = bVar1 | 0x10;
  }
  if ((*(byte *)(param_1 + 4) & 0x80) != 0) {
    bVar1 = bVar1 | 0x20;
  }
  return bVar1;
}

