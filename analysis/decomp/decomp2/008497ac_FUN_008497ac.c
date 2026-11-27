// 008497ac FUN_008497ac size=59

undefined4 FUN_008497ac(int param_1)

{
  char cVar1;
  int iVar2;
  
  if (*(char *)(*(int *)(param_1 + 0x18) + 0x3d) != '\0') {
    cVar1 = FUN_00846294(param_1);
    if (cVar1 != '\0') {
      iVar2 = FUN_00803d34(*(int **)(param_1 + 0x10),(int)PTR_PTR_00845b1c);
      if (*(uint *)(iVar2 + 0x6c) == (uint)*(byte *)(*(int *)(param_1 + 0x18) + 0x3f)) {
        return CONCAT31((int3)(*(uint *)(iVar2 + 0x6c) >> 8),1);
      }
    }
  }
  return 0;
}

