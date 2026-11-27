// 0086af7c FUN_0086af7c size=78

void FUN_0086af7c(void)

{
  int iVar1;
  
  if (-1 < DAT_008c85b0) {
    iVar1 = DAT_008c85b0 + 1;
    do {
      (**(code **)PTR_DAT_008c3f38)();
      glTexGenf();
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  (**(code **)PTR_DAT_008c3f38)();
  return;
}

