// 008027cc FUN_008027cc size=32

undefined4 FUN_008027cc(void)

{
  int *piVar1;
  
  piVar1 = FUN_00806a04();
  if (*piVar1 == 0) {
    return 0;
  }
  piVar1 = FUN_00806a04();
  return *(undefined4 *)(*piVar1 + 8);
}

