// 0084b934 FUN_0084b934 size=72

void FUN_0084b934(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (*(int *)(param_1 + 100) != 0) {
    iVar1 = FUN_0084baa4(*(int *)(param_1 + 100));
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        iVar2 = FUN_0084bab4(*(int *)(param_1 + 100),iVar3);
        if (((param_1 != iVar2) && (*(char *)(iVar2 + 0x3d) != '\0')) &&
           (*(char *)(iVar2 + 0x3f) == *(char *)(param_1 + 0x3f))) {
          FUN_0084b97c(iVar2,0);
        }
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return;
}

