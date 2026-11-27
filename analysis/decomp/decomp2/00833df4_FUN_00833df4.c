// 00833df4 FUN_00833df4 size=52

void FUN_00833df4(int *param_1,undefined1 param_2)

{
  bool bVar1;
  int *piVar2;
  
  *(undefined1 *)(param_1 + 0x84) = param_2;
  bVar1 = FUN_00840b60((int)param_1);
  if (bVar1) {
    piVar2 = FUN_008509e8(param_1);
    if (piVar2 != (int *)0x0) {
      FUN_0083b254((int)piVar2,0xb007,0,piVar2[0x88]);
    }
  }
  return;
}

