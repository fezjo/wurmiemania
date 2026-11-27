// 00803be8 FUN_00803be8 size=32

void FUN_00803be8(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = param_1;
  do {
    iVar1 = *(int *)(*piVar2 + -0x40);
    piVar2 = *(int **)(*piVar2 + -0x24);
    if (iVar1 != 0) {
      FUN_0080539c((int)param_1,iVar1);
    }
  } while (piVar2 != (int *)0x0);
  return;
}

