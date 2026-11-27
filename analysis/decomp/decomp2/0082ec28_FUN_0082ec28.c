// 0082ec28 FUN_0082ec28 size=39

undefined4 FUN_0082ec28(void)

{
  int iVar1;
  
  if (((DAT_008c5a38 == 0) || (iVar1 = (*DAT_008c5a0c)(), iVar1 == 0)) ||
     (iVar1 = (*DAT_008c5a08)(), iVar1 == 0)) {
    return 0;
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

