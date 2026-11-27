// 00877588 FUN_00877588 size=60

void FUN_00877588(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (*PTR_DAT_008c3ebc != '\0') {
    iVar1 = FUN_0081a0a0(param_1);
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        iVar2 = FUN_00877600(param_1,iVar3);
        FUN_008772cc(iVar2,param_2);
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return;
}

