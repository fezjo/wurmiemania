// 0087cda4 FUN_0087cda4 size=84

void FUN_0087cda4(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  int iVar3;
  
  iVar3 = 0;
  if (param_1[0x18] != 0) {
    while (iVar3 < *(int *)(param_1[0x18] + 0xc)) {
      piVar1 = *(int **)(*(int *)(param_1[0x18] + 8) + iVar3 * 4);
      FUN_0087cda4(piVar1);
      uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0087bb40);
      if ((char)uVar2 == '\0') {
        iVar3 = iVar3 + 1;
      }
      else {
        FUN_00803d80(param_1,piVar1,CONCAT31((int3)((uint)extraout_ECX >> 8),1));
        FUN_00803b84(piVar1);
      }
    }
  }
  return;
}

