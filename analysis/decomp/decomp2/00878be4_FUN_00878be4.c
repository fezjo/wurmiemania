// 00878be4 FUN_00878be4 size=96

int FUN_00878be4(int param_1,uint *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  
  iVar1 = FUN_00878788(PTR_PTR_008738fc,(int)param_2);
  iVar2 = FUN_0081a0a0(param_1);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      iVar3 = FUN_0081a0a8(param_1,iVar4);
      bVar5 = *(int *)(iVar3 + 0x14) == iVar1;
      if ((bVar5) && (FUN_00804d40(*(uint **)(iVar3 + 0x10),param_2), bVar5)) {
        return iVar3;
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return 0;
}

