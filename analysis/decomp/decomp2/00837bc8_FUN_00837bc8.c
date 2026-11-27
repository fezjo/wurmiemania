// 00837bc8 FUN_00837bc8 size=65

bool FUN_00837bc8(void)

{
  undefined4 uVar1;
  HWND hWnd;
  HWND hWndParent;
  BOOL BVar2;
  int in_stack_00000004;
  
  uVar1 = FUN_00803d10(*(int **)(in_stack_00000004 + -0x10),(int)PTR_LAB_008364a4);
  if ((char)uVar1 == '\0') {
    return false;
  }
  hWnd = (HWND)FUN_00840888(*(int **)(in_stack_00000004 + -0x14));
  hWndParent = (HWND)FUN_00840888(*(int **)(in_stack_00000004 + -0x10));
  BVar2 = IsChild(hWndParent,hWnd);
  return (bool)('\x01' - (BVar2 == 0));
}

