// 0085b840 FUN_0085b840 size=66

void FUN_0085b840(void)

{
  int iVar1;
  HMODULE hLibModule;
  int iVar2;
  
  if (DAT_008c7ed8 != (int *)0x0) {
    iVar1 = (**(code **)(*DAT_008c7ed8 + 0x14))();
    if (-1 < iVar1 + -1) {
      iVar2 = 0;
      do {
        hLibModule = (HMODULE)(**(code **)(*DAT_008c7ed8 + 0x18))(DAT_008c7ed8,iVar2);
        FreeLibrary(hLibModule);
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    FUN_00803b84(DAT_008c7ed8);
  }
  return;
}

