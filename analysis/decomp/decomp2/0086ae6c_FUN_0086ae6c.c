// 0086ae6c FUN_0086ae6c size=52

void FUN_0086ae6c(void)

{
  int iVar1;
  
  if (-1 < DAT_008c85b0) {
    iVar1 = DAT_008c85b0 + 1;
    do {
      (**(code **)PTR_DAT_008c3fb8)();
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

