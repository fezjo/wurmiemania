// 0086aea0 FUN_0086aea0 size=55

void FUN_0086aea0(void)

{
  int iVar1;
  
  if (-1 < DAT_008c85b0) {
    iVar1 = DAT_008c85b0 + 1;
    do {
      (**(code **)PTR_DAT_008c3bec)();
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

