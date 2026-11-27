// 0082de74 FUN_0082de74 size=40

int FUN_0082de74(void)

{
  byte bVar1;
  int iVar2;
  
  if (DAT_008c596c != (code *)0x0) {
    iVar2 = (*DAT_008c596c)();
    if (iVar2 != 0) {
      bVar1 = 1;
      goto LAB_0082de94;
    }
  }
  bVar1 = 0;
LAB_0082de94:
  return -(uint)bVar1;
}

