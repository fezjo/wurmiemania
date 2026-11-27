// 00849850 FUN_00849850 size=50

undefined4 FUN_00849850(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_0084630c(param_1);
  if (cVar1 != '\0') {
    iVar2 = FUN_00803d34(*(int **)(param_1 + 0x10),(int)PTR_PTR_00845b1c);
    if (*(char *)(iVar2 + 0x86) == *(char *)(*(int *)(param_1 + 0x18) + 0x3e)) {
      return CONCAT31((int3)((uint)iVar2 >> 8),1);
    }
  }
  return 0;
}

