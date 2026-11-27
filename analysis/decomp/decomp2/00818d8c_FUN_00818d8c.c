// 00818d8c FUN_00818d8c size=86

void FUN_00818d8c(void)

{
  LPVOID pvVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  pvVar1 = FUN_00806a04();
  piVar2 = *(int **)((int)pvVar1 + 0xc);
  if (piVar2 == (int *)0x0) {
    piVar2 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX);
    pvVar1 = FUN_00806a04();
    *(int **)((int)pvVar1 + 0xc) = piVar2;
  }
  pvVar1 = FUN_00806a04();
  FUN_00819188(piVar2,*(int *)((int)pvVar1 + 8));
  uVar3 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  pvVar1 = FUN_00806a04();
  *(undefined4 *)((int)pvVar1 + 8) = uVar3;
  return;
}

