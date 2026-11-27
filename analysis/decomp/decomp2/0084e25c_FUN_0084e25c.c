// 0084e25c FUN_0084e25c size=71

void FUN_0084e25c(int *param_1)

{
  HANDLE pvVar1;
  
  if ((PTR_DAT_008c4104[0xd] != '\0') && (*(char *)((int)param_1 + 0x41) != '\0')) {
    pvVar1 = FUN_008490a8((POINT *)(param_1 + 0x16));
    if (pvVar1 == (HANDLE)0x0) {
      FUN_0084da18(param_1,*(char *)(*(int *)PTR_DAT_008c3eb8 + 0x34));
      *(undefined1 *)((int)param_1 + 0x41) = 1;
    }
    else {
      FUN_0084da18(param_1,*(char *)((int)pvVar1 + 0x5f));
      *(undefined1 *)((int)param_1 + 0x41) = 1;
    }
  }
  return;
}

