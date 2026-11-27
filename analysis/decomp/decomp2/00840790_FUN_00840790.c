// 00840790 FUN_00840790 size=56

void FUN_00840790(int param_1)

{
  tagRECT local_14;
  
  FUN_00839a5c(param_1,&local_14.left);
  InflateRect(&local_14,1,1);
  InvalidateRect(*(HWND *)(*(int *)(param_1 + 0x30) + 0x180),&local_14,-1);
  return;
}

