// 00804e44 thunk_FUN_00804e00 size=5

int thunk_FUN_00804e00(int *param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar4 = *param_1;
  if ((iVar4 != 0) && (*(int *)(iVar4 + -8) != 1)) {
    puVar3 = FUN_008049f8(*(int *)(iVar4 + -4));
    puVar2 = (undefined4 *)*param_1;
    *param_1 = (int)puVar3;
    FUN_00802944(puVar2,puVar3,puVar2[-1]);
    if (0 < (int)puVar2[-2]) {
      LOCK();
      piVar1 = puVar2 + -2;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (*piVar1 == 0) {
        FUN_0080275c((int)(puVar2 + -2));
      }
    }
    iVar4 = *param_1;
  }
  return iVar4;
}

