// 00802b44 FUN_00802b44 size=13

void FUN_00802b44(void)

{
  ushort in_FPUStatusWord;
  unkbyte10 in_ST0;
  
  fsin(in_ST0);
  if ((in_FPUStatusWord & 0x400) == 0) {
    return;
  }
  return;
}

