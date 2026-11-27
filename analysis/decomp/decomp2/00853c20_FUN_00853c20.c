// 00853c20 FUN_00853c20 size=19

int FUN_00853c20(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x25c);
  if (iVar1 == 0) {
    iVar1 = *(int *)(DAT_008c5be0 + 0x40);
  }
  return iVar1;
}

