// 00859450 FUN_00859450 size=50

undefined4 FUN_00859450(int param_1,undefined4 param_2)

{
  int *piVar1;
  char cVar2;
  
  piVar1 = *(int **)(param_1 + 0x84);
  if (piVar1 != (int *)0x0) {
    cVar2 = (**(code **)(*piVar1 + 0xdc))(piVar1,param_2);
    if (cVar2 != '\0') {
      FUN_0085a3c8(param_1);
    }
  }
  return 0;
}

