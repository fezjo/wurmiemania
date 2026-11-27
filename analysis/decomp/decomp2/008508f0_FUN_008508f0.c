// 008508f0 FUN_008508f0 size=56

byte FUN_008508f0(uint param_1)

{
  SHORT SVar1;
  byte bVar2;
  
  bVar2 = DAT_00850928;
  SVar1 = GetKeyState(0x10);
  if (SVar1 < 0) {
    bVar2 = bVar2 | 1;
  }
  SVar1 = GetKeyState(0x11);
  if (SVar1 < 0) {
    bVar2 = bVar2 | 4;
  }
  if ((param_1 & 0x20000000) != 0) {
    bVar2 = bVar2 | 2;
  }
  return bVar2;
}

