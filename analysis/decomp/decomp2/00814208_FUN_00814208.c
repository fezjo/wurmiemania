// 00814208 FUN_00814208 size=57

undefined4 FUN_00814208(void)

{
  undefined3 uVar1;
  uint in_stack_00000004;
  int in_stack_00000008;
  uint in_stack_0000000c;
  int in_stack_00000010;
  
  if (in_stack_00000010 == in_stack_00000008) {
    if (in_stack_0000000c < in_stack_00000004) {
      return 0;
    }
  }
  else if (in_stack_00000010 < in_stack_00000008) {
    return 0;
  }
  uVar1 = (undefined3)(in_stack_0000000c >> 8);
  if (in_stack_00000010 == in_stack_00000008) {
    if (in_stack_0000000c <= in_stack_00000004) {
LAB_0081423b:
      return CONCAT31(uVar1,1);
    }
  }
  else if (in_stack_00000010 <= in_stack_00000008) goto LAB_0081423b;
  return CONCAT31(uVar1,2);
}

