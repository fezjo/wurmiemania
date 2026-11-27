// 0086b06c FUN_0086b06c size=79

void FUN_0086b06c(void)

{
  int iVar1;
  
  if (-1 < DAT_008c85b0) {
    iVar1 = DAT_008c85b0 + 1;
    do {
      (**(code **)PTR_DAT_008c3f38)();
      glTexGeniv();
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  (**(code **)PTR_DAT_008c3f38)();
  return;
}

