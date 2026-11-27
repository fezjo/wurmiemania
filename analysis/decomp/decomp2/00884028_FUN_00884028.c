// 00884028 FUN_00884028 size=148

LRESULT FUN_00884028(void)

{
  undefined4 *puVar1;
  BOOL BVar2;
  LRESULT LVar3;
  int iVar4;
  int in_stack_00000004;
  WPARAM in_stack_00000008;
  int in_stack_0000000c;
  
  if (in_stack_00000004 == 0) {
    if (*(int *)(in_stack_0000000c + 8) == 2) {
      iVar4 = DAT_008c8750 + -1;
      while (-1 < iVar4) {
        BVar2 = IsChild(*(HWND *)(in_stack_0000000c + 0xc),*(HWND *)(DAT_008c8754 + iVar4 * 4));
        if (BVar2 != 0) {
          puVar1 = (undefined4 *)(DAT_008c8758 + iVar4 * 8);
          (*(code *)*puVar1)(puVar1[1],0);
        }
        do {
          iVar4 = iVar4 + -1;
        } while (DAT_008c8750 <= iVar4);
      }
    }
    CallNextHookEx(DAT_008c875c,0,in_stack_00000008,in_stack_0000000c);
    LVar3 = 0;
  }
  else {
    LVar3 = CallNextHookEx(DAT_008c875c,in_stack_00000004,in_stack_00000008,in_stack_0000000c);
  }
  return LVar3;
}

