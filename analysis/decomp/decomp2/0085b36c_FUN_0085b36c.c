// 0085b36c FUN_0085b36c size=52

void FUN_0085b36c(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = &DAT_008c5c70;
  do {
    *puVar1 = &DAT_008c2fb0;
    puVar1[1] = iVar2;
    puVar1[3] = 0;
    puVar1[2] = iVar2 << 8 | 0x8000000c;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 4;
  } while (iVar2 != 0x100);
  return;
}

