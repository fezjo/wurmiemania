// 00877614 FUN_00877614 size=95

char FUN_00877614(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char cVar4;
  int iVar5;
  
  cVar4 = '\0';
  if ((param_1 != 0) && (iVar1 = FUN_0081a0a0(param_1), -1 < iVar1 + -1)) {
    iVar5 = 0;
    do {
      iVar2 = FUN_00877600(param_1,iVar5);
      if (*(int *)(iVar2 + 0x10) == param_2) {
        if (cVar4 == '\0') {
          iVar2 = FUN_00877600(param_1,iVar5);
          uVar3 = FUN_00876050(*(int *)(iVar2 + 0xc));
          if ((char)uVar3 == '\0') {
            cVar4 = '\0';
            goto LAB_00877667;
          }
        }
        cVar4 = '\x01';
      }
LAB_00877667:
      iVar5 = iVar5 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return cVar4;
}

