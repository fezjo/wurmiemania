// 0084da3c FUN_0084da3c size=37

void FUN_0084da3c(int *param_1,undefined4 param_2,DWORD param_3)

{
  HANDLE pvVar1;
  
  if (*(char *)((int)param_1 + 0x41) != '\0') {
    pvVar1 = FUN_00836f9c((HWND)param_1[0xe],param_2,param_3);
    if (pvVar1 != (HANDLE)0x0) {
      FUN_0084da18(param_1,*(char *)((int)pvVar1 + 0x5f));
      *(undefined1 *)((int)param_1 + 0x41) = 1;
    }
  }
  return;
}

