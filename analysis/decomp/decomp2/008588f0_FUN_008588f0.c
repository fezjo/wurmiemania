// 008588f0 FUN_008588f0 size=74

void FUN_008588f0(void)

{
  HDC hDC;
  HICON hIcon;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int in_stack_00000004;
  tagPAINTSTRUCT local_44;
  
  hDC = BeginPaint(*(HWND *)(*(int *)(in_stack_00000004 + -4) + 0x30),&local_44);
  hIcon = (HICON)FUN_00859040(*(int *)(in_stack_00000004 + -4),extraout_EDX,extraout_ECX);
  DrawIcon(hDC,0,0,hIcon);
  EndPaint(*(HWND *)(*(int *)(in_stack_00000004 + -4) + 0x30),&local_44);
  return;
}

