// 00803518 FUN_00803518 size=30

undefined4 FUN_00803518(undefined *param_1)

{
  uint uVar1;
  uint3 uVar2;
  
  do {
    uVar1 = FUN_008031fc(param_1);
    uVar2 = (uint3)(uVar1 >> 8);
    if (0x20 < (byte)uVar1) {
      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
      return (uint)uVar2 << 8;
    }
  } while ((char)(uVar1 >> 8) != '\x1a');
  return CONCAT31(uVar2,1);
}

