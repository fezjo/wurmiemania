// 00817f20 FUN_00817f20 size=95

int FUN_00817f20(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)(*(int *)(param_1 + 4) + 8);
  if (-1 < iVar4 + -1) {
    iVar3 = 0;
    do {
      iVar2 = FUN_00819334(*(undefined4 **)(param_1 + 4),iVar3);
      cVar1 = FUN_00803ae8(iVar2,param_2);
      if (cVar1 != '\0') {
        return iVar2;
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar4 = (**(code **)(**(int **)(param_1 + 8) + 0x54))(*(int **)(param_1 + 8),param_2);
  if (iVar4 < 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = (**(code **)(**(int **)(param_1 + 8) + 0x18))(*(int **)(param_1 + 8),iVar4);
  }
  return iVar4;
}

