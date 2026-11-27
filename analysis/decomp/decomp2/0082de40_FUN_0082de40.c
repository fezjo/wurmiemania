// 0082de40 FUN_0082de40 size=52

int FUN_0082de40(void)

{
  byte bVar1;
  int iVar2;
  
  if (DAT_008c5968 != (code *)0x0) {
    iVar2 = (*DAT_008c5968)();
    if (iVar2 != 0) {
      bVar1 = 1;
      goto LAB_0082de6c;
    }
  }
  bVar1 = 0;
LAB_0082de6c:
  return -(uint)bVar1;
}

