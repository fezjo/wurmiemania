// 00883414 FUN_00883414 size=75

void FUN_00883414(int param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x60) == '\x01') {
    if (DAT_008c8740 != (int *)0x0) {
      iVar1 = FUN_00819390((int)DAT_008c8740,param_1);
      if (-1 < iVar1) {
        FUN_00819480(DAT_008c8740,iVar1,0);
        return;
      }
    }
  }
  else if (*(char *)(param_1 + 0x60) == '\x02') {
    iVar1 = *(int *)PTR_DAT_008c3eb8;
    *(undefined4 *)(iVar1 + 0x100) = 0;
    *(undefined4 *)(iVar1 + 0x104) = 0;
  }
  return;
}

