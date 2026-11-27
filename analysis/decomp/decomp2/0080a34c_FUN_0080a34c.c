// 0080a34c FUN_0080a34c size=57

undefined4 FUN_0080a34c(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  if ((param_1 & 3) == 0) {
    uVar2 = param_1 & 0xffff;
    uVar1 = uVar2 / 100;
    if ((uVar2 % 100 != 0) || (uVar1 = 0, uVar2 % 400 == 0)) {
      return CONCAT31((int3)(uVar1 >> 8),1);
    }
  }
  return 0;
}

