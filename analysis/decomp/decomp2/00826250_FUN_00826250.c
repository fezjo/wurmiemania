// 00826250 FUN_00826250 size=32

int FUN_00826250(short param_1)

{
  if (((param_1 == 1) || (param_1 == 4)) || (param_1 == 8)) {
    return 1 << ((byte)param_1 & 0x1f);
  }
  return 0;
}

