// 00838fb4 FUN_00838fb4 size=55

undefined4 FUN_00838fb4(int param_1)

{
  char cVar1;
  int iVar2;
  uint *puVar3;
  undefined1 uVar4;
  
  cVar1 = FUN_008462d0(param_1);
  uVar4 = cVar1 == '\0';
  if (!(bool)uVar4) {
    iVar2 = FUN_00803d34(*(int **)(param_1 + 0x10),(int)PTR_PTR_00845b1c);
    puVar3 = FUN_00804d40(*(uint **)(*(int *)(param_1 + 0x18) + 0x80),*(uint **)(iVar2 + 0x7c));
    if ((bool)uVar4) {
      return CONCAT31((int3)((uint)puVar3 >> 8),1);
    }
  }
  return 0;
}

