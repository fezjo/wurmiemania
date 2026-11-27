// 00846740 FUN_00846740 size=95

void FUN_00846740(int *param_1,uint *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined1 in_ZF;
  
  FUN_00804d40(param_2,(uint *)param_1[0x1f]);
  if (!(bool)in_ZF) {
    iVar2 = *(int *)(param_1[0x14] + 8);
    if (-1 < iVar2 + -1) {
      iVar3 = 0;
      do {
        piVar1 = (int *)FUN_00803d34(*(int **)(*(int *)(param_1[0x14] + 4) + iVar3 * 4),
                                     (int)PTR_PTR_00845c24);
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 0x68))(piVar1,param_2);
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_00804988(param_1 + 0x1f,param_2);
    (**(code **)(*param_1 + 0x30))();
  }
  return;
}

