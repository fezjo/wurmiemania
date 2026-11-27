// 0080e4d8 FUN_0080e4d8 size=46

HRESULT FUN_0080e4d8(void)

{
  HRESULT HVar1;
  VARIANTARG *in_stack_00000004;
  VARIANTARG *in_stack_00000008;
  int in_stack_0000000c;
  USHORT in_stack_00000010;
  VARTYPE in_stack_00000014;
  
  if (in_stack_0000000c == 0x400) {
    HVar1 = VariantChangeType(in_stack_00000004,in_stack_00000008,in_stack_00000010,
                              in_stack_00000014);
  }
  else {
    HVar1 = -0x7fffbfff;
  }
  return HVar1;
}

