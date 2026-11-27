// 00846be8 FUN_00846be8 size=30

int FUN_00846be8(uint param_1)

{
  int iVar1;
  
  iVar1 = FUN_00824988(param_1);
  if (iVar1 == 0x1fffffff) {
    return -1;
  }
  if (iVar1 == 0x20000000) {
    iVar1 = -0x1000000;
  }
  return iVar1;
}

