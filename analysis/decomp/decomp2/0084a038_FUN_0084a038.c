// 0084a038 FUN_0084a038 size=73

undefined4 FUN_0084a038(int param_1)

{
  undefined4 uVar1;
  HMENU pHVar2;
  
  if (*(int *)(param_1 + 0x34) == 0) {
    uVar1 = FUN_00803d10(*(int **)(param_1 + 4),(int)PTR_PTR_00848d00);
    if ((char)uVar1 == '\0') {
      pHVar2 = CreateMenu();
      *(HMENU *)(param_1 + 0x34) = pHVar2;
    }
    else {
      pHVar2 = CreatePopupMenu();
      *(HMENU *)(param_1 + 0x34) = pHVar2;
    }
    if (*(int *)(param_1 + 0x34) == 0) {
      FUN_008490e0((undefined4 *)PTR_PTR_008c3bc8);
    }
    FUN_00849dc8(param_1);
  }
  return *(undefined4 *)(param_1 + 0x34);
}

