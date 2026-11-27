// 00836ff8 FUN_00836ff8 size=39

LRESULT FUN_00836ff8(UINT param_1,WPARAM param_2,LPARAM param_3)

{
  LRESULT LVar1;
  
  if (*(HWND *)(*(int *)PTR_DAT_008c3eb8 + 0x30) == (HWND)0x0) {
    return 0;
  }
  LVar1 = SendMessageA(*(HWND *)(*(int *)PTR_DAT_008c3eb8 + 0x30),param_1,param_2,param_3);
  return LVar1;
}

