// 0080273c FUN_0080273c size=32

int FUN_0080273c(int param_1)

{
  int iVar1;
  
  if (param_1 < 1) {
    iVar1 = 0;
  }
  else {
    iVar1 = (*(code *)PTR_FUN_008c2044)();
    if (iVar1 == 0) {
      FUN_00802898(1);
    }
  }
  return iVar1;
}

