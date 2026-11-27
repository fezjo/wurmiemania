// 008585cc FUN_008585cc size=111

undefined4 FUN_008585cc(void)

{
  HWND pHVar1;
  uint uVar2;
  undefined4 uVar3;
  HWND in_stack_00000004;
  undefined4 *in_stack_00000008;
  
  uVar3 = 0xffffffff;
  pHVar1 = GetWindow(in_stack_00000004,4);
  if (pHVar1 != *(HWND *)(DAT_008c5bdc + 0x30)) {
    return 0xffffffff;
  }
  uVar2 = GetWindowLongA(in_stack_00000004,-0x14);
  if (((uVar2 & 8) == 0) ||
     (((*(int **)(DAT_008c5bdc + 0x44) != (int *)0x0 && (*(char *)(in_stack_00000008 + 1) == '\0'))
      && (pHVar1 = (HWND)FUN_00840888(*(int **)(DAT_008c5bdc + 0x44)), in_stack_00000004 == pHVar1))
     )) {
    *in_stack_00000008 = in_stack_00000004;
    uVar3 = 0;
  }
  else {
    FUN_00819188(*(int **)(DAT_008c5bdc + 0x90),(int)in_stack_00000004);
  }
  return uVar3;
}

