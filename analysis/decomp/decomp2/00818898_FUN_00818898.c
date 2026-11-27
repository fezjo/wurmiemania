// 00818898 FUN_00818898 size=52

void FUN_00818898(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 auStack_20c [128];
  
  for (iVar1 = param_2; -1 < iVar1; iVar1 = iVar1 + -1) {
  }
  puVar2 = auStack_20c + 0x80;
  if (-1 < param_2) {
    iVar1 = param_2 + 1;
    do {
      FUN_00818828((undefined **)*puVar2);
      puVar2 = puVar2 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

