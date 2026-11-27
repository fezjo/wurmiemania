// 0080275c FUN_0080275c size=32

int FUN_0080275c(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = (*(code *)PTR_FUN_008c2048)();
    if (iVar1 != 0) {
      FUN_00802898(CONCAT31((int3)((uint)iVar1 >> 8),2));
    }
  }
  return iVar1;
}

