// 00825dbc FUN_00825dbc size=112

void FUN_00825dbc(int *param_1,byte param_2)

{
  int *piVar1;
  byte bVar2;
  
  bVar2 = ~*(byte *)(param_1 + 2) & param_2;
  if (DAT_00825e2c != bVar2) {
    if ((bVar2 & 1) != 0) {
      (**(code **)(*param_1 + 0x14))();
      if (param_1[1] == 0) {
        piVar1 = FUN_0080c468((int *)PTR_DAT_00816994,'\x01',(undefined4 *)PTR_PTR_008c3cf4);
        FUN_00804350((int)piVar1);
      }
    }
    if ((bVar2 & 2) != 0) {
      FUN_00825e58((int)param_1);
    }
    if ((bVar2 & 4) != 0) {
      FUN_00825e84((int)param_1);
    }
    if ((bVar2 & 8) != 0) {
      FUN_00825eb4((int)param_1);
    }
    *(byte *)(param_1 + 2) = bVar2 | *(byte *)(param_1 + 2);
  }
  return;
}

