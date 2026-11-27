// 00857f08 FUN_00857f08 size=65

LRESULT FUN_00857f08(void)

{
  LRESULT LVar1;
  int in_stack_00000004;
  WPARAM in_stack_00000008;
  LPARAM in_stack_0000000c;
  
  LVar1 = CallNextHookEx(DAT_008c5bf4,in_stack_00000004,in_stack_00000008,in_stack_0000000c);
  if ((-1 < in_stack_00000004) && (DAT_008c5bdc != 0)) {
    FUN_00859450(DAT_008c5bdc,in_stack_0000000c);
  }
  return LVar1;
}

