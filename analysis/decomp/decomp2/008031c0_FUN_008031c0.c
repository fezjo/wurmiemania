// 008031c0 FUN_008031c0 size=58

bool FUN_008031c0(undefined *param_1)

{
  short sVar1;
  
  if (param_1 == &DAT_008c504c) {
    uRam008c5052 = (ushort)DAT_008c2038;
    FUN_00802bf8(&DAT_008c504c);
  }
  sVar1 = *(short *)(param_1 + 4);
  if (sVar1 != -0x284f) {
    FUN_008028c4(0x68);
  }
  return sVar1 == -0x284f;
}

