// 0086edc8 FUN_0086edc8 size=20

void FUN_0086edc8(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    *(undefined4 *)(param_1 + 0x90 + iVar1 * 4) = 0xffffffff;
    iVar1 = iVar1 + 1;
  } while (iVar1 != 8);
  return;
}

