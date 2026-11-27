// 00842308 FUN_00842308 size=36

void FUN_00842308(int param_1)

{
  bool bVar1;
  
  bVar1 = FUN_00846d98(param_1);
  if ((bVar1) && (*(int *)(param_1 + 0x6c) != 0)) {
    ImageList_DragLeave(*(HWND *)(param_1 + 0x6c));
    *(undefined4 *)(param_1 + 0x6c) = 0;
  }
  return;
}

