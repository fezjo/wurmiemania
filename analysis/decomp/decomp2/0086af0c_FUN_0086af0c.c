// 0086af0c FUN_0086af0c size=58

void FUN_0086af0c(void)

{
  int iVar1;
  
  if (-1 < DAT_008c85b0) {
    iVar1 = DAT_008c85b0 + 1;
    do {
      (**(code **)PTR_DAT_008c4090)();
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

