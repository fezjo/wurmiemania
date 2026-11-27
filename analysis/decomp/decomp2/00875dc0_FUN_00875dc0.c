// 00875dc0 FUN_00875dc0 size=122

void FUN_00875dc0(int *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  if (param_2 == (undefined4 *)0x0) {
    FUN_00803b84((int *)param_1[9]);
    piVar3 = FUN_00874ca0((int *)PTR_PTR_008726e8,'\x01',param_1);
    param_1[9] = (int)piVar3;
    piVar3[9] = (int)param_1;
    piVar3[8] = (int)&LAB_008770ac;
  }
  else {
    iVar1 = FUN_00803acc((undefined4 *)param_1[9]);
    iVar2 = FUN_00803acc(param_2);
    if (iVar1 != iVar2) {
      FUN_00803b84((int *)param_1[9]);
      iVar1 = FUN_00803acc(param_2);
      iVar1 = (**(code **)(iVar1 + 0xc))(iVar1,1,param_1);
      param_1[9] = iVar1;
      *(int **)(iVar1 + 0x24) = param_1;
      *(undefined1 **)(iVar1 + 0x20) = &LAB_008770ac;
    }
    (**(code **)(*(int *)param_1[9] + 8))((int *)param_1[9],param_2);
  }
  return;
}

