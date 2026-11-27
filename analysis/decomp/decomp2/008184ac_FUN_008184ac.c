// 008184ac FUN_008184ac size=79

void FUN_008184ac(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(*(int *)(param_1 + 4) + 8);
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 4),iVar4);
      iVar1 = FUN_00819390(*(int *)(iVar1 + 0xc),param_2);
      if (-1 < iVar1) {
        return;
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  piVar2 = FUN_00817e64((int *)PTR_DAT_00817cd8,'\x01',param_2);
  FUN_00819188(*(int **)(param_1 + 4),(int)piVar2);
  return;
}

