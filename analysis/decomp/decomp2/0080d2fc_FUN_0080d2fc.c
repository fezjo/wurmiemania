// 0080d2fc FUN_0080d2fc size=21

undefined4 FUN_0080d2fc(void)

{
  bool bVar1;
  
  bVar1 = DAT_008c5744 < 0x1f;
  if (DAT_008c5744 < 0x20) {
    bVar1 = ((byte)(&DAT_008c2338)[(int)DAT_008c5744 >> 3] >> (DAT_008c5744 & 7) & 1) != 0;
  }
  return CONCAT31((int3)(DAT_008c5744 >> 8),bVar1);
}

