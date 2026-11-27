// 0084bfcc FUN_0084bfcc size=44

void FUN_0084bfcc(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = FUN_0084baa4(param_1);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      piVar2 = (int *)FUN_0084bab4(param_1,iVar3);
      (**(code **)(*piVar2 + 0x40))();
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

