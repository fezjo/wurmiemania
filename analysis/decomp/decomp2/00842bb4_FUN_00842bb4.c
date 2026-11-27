// 00842bb4 FUN_00842bb4 size=28

int FUN_00842bb4(int param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x18);
  while( true ) {
    if (iVar2 == 0) {
      return 0;
    }
    cVar1 = FUN_008425d8(iVar2);
    if (cVar1 != '\0') break;
    iVar2 = *(int *)(iVar2 + 0x18);
  }
  return iVar2;
}

