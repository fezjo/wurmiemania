// 00802af8 FUN_00802af8 size=11

byte FUN_00802af8(byte param_1)

{
  if ((0x60 < param_1) && (param_1 < 0x7b)) {
    param_1 = param_1 - 0x20;
  }
  return param_1;
}

