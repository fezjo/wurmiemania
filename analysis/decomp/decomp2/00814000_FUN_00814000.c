// 00814000 FUN_00814000 size=36

uint FUN_00814000(uint param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & 0xffff0fff;
  if (0x14 < (ushort)uVar1) {
    if ((ushort)uVar1 == 0x100) {
      uVar1 = CONCAT22((short)(uVar1 >> 0x10),8);
    }
    else {
      FUN_0080f3e4();
    }
  }
  return uVar1;
}

