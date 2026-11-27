// 00821cd4 FUN_00821cd4 size=84

void FUN_00821cd4(int *param_1)

{
  int *piVar1;
  
  while ((undefined4 *)param_1[4] != (undefined4 *)0x0) {
    piVar1 = (int *)FUN_0081941c((undefined4 *)param_1[4]);
    if (((*(byte *)((int)piVar1 + 0x1d) & 1) == 0) &&
       (DAT_00821d28 != (DAT_00821d28 & *(ushort *)(param_1 + 7)))) {
      FUN_00821c1c((int)param_1,(int)piVar1);
    }
    else {
      FUN_00821c9c(param_1,(int)piVar1);
    }
    (**(code **)(*piVar1 + -4))(piVar1,1);
  }
  return;
}

