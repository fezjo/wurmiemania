// 0086b01c FUN_0086b01c size=79

void FUN_0086b01c(void)

{
  int iVar1;
  
  if (-1 < DAT_008c85b0) {
    iVar1 = DAT_008c85b0 + 1;
    do {
      (**(code **)PTR_DAT_008c3f38)();
      glTexGeni();
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  (**(code **)PTR_DAT_008c3f38)();
  return;
}

