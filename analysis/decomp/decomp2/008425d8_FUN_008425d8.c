// 008425d8 FUN_008425d8 size=52

undefined1 FUN_008425d8(int param_1)

{
  char cVar1;
  int iVar2;
  undefined1 uVar3;
  
  if (*(int *)(param_1 + 4) == 0) {
    for (iVar2 = FUN_00842bd0(param_1); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0xc)) {
      cVar1 = FUN_008425d8(iVar2);
      if (cVar1 != '\0') {
        return 1;
      }
    }
    uVar3 = 0;
  }
  else {
    uVar3 = *(undefined1 *)(*(int *)(param_1 + 4) + 0x57);
  }
  return uVar3;
}

