// 00806318 FUN_00806318 size=48

int * FUN_00806318(int *param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  
  if (param_2 == (int *)0x0) {
    piVar2 = (int *)*param_1;
    if (piVar2 != (int *)0x0) {
      *param_1 = 0;
      (**(code **)(*piVar2 + 8))();
      param_1 = piVar2;
    }
    return param_1;
  }
  iVar1 = (**(code **)*param_2)();
  if (iVar1 != 0) {
    piVar2 = (int *)FUN_00802898(CONCAT31((int3)((uint)iVar1 >> 8),0x17));
    return piVar2;
  }
  if ((int *)*param_1 != (int *)0x0) {
    (**(code **)(*(int *)*param_1 + 8))();
  }
  *param_1 = (int)param_2;
  return param_2;
}

