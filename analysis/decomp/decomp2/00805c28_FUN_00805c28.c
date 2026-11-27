// 00805c28 FUN_00805c28 size=58

int * FUN_00805c28(int *param_1,int param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  
  piVar3 = (int *)*param_1;
  if (piVar3 != (int *)0x0) {
    *param_1 = 0;
    LOCK();
    piVar1 = piVar3 + -2;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (*piVar1 == 0) {
      puVar2 = *(undefined4 **)(*(byte *)(param_2 + 1) + 6 + param_2);
      if ((puVar2 != (undefined4 *)0x0) && (piVar3[-1] != 0)) {
        piVar3 = FUN_008053e8(piVar3,(char *)*puVar2,piVar3[-1]);
      }
      FUN_0080275c((int)(piVar3 + -2));
    }
  }
  return param_1;
}

