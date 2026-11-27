// 00842afc FUN_00842afc size=15

void FUN_00842afc(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 8);
  do {
    iVar1 = *(int *)(iVar1 + 0xc);
  } while (iVar1 != 0);
  return;
}

