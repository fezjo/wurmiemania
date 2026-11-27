// 00818e14 FUN_00818e14 size=89

void FUN_00818e14(void)

{
  int *piVar1;
  LPVOID pvVar2;
  undefined4 uVar3;
  
  pvVar2 = FUN_00806a04();
  FUN_00803b84(*(int **)((int)pvVar2 + 8));
  pvVar2 = FUN_00806a04();
  piVar1 = *(int **)((int)pvVar2 + 0xc);
  uVar3 = FUN_0081941c(piVar1);
  pvVar2 = FUN_00806a04();
  *(undefined4 *)((int)pvVar2 + 8) = uVar3;
  FUN_008191d4(piVar1,piVar1[2] + -1);
  if (piVar1[2] == 0) {
    pvVar2 = FUN_00806a04();
    *(undefined4 *)((int)pvVar2 + 0xc) = 0;
    FUN_00803b84(piVar1);
  }
  return;
}

