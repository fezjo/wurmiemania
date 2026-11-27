// 008497e8 FUN_008497e8 size=50

undefined4 FUN_008497e8(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_008462e4(param_1);
  if (cVar1 != '\0') {
    iVar2 = FUN_00803d34(*(int **)(param_1 + 0x10),(int)PTR_PTR_00845b1c);
    if (*(int *)(iVar2 + 0x80) == *(int *)(*(int *)(param_1 + 0x18) + 0x40)) {
      return CONCAT31((int3)((uint)*(int *)(iVar2 + 0x80) >> 8),1);
    }
  }
  return 0;
}

