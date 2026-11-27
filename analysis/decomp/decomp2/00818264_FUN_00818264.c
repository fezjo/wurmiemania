// 00818264 FUN_00818264 size=68

int FUN_00818264(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar2 = *(int *)(*(int *)(param_1 + 4) + 8);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 4),iVar4);
      iVar3 = FUN_00817df4(PTR_DAT_00817cd8,iVar1,iVar3,param_2);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return iVar3;
}

