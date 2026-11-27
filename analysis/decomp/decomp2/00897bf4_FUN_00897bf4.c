// 00897bf4 FUN_00897bf4 size=141

void FUN_00897bf4(void)

{
  uint uVar1;
  int extraout_EDX;
  int extraout_EDX_00;
  int in_stack_00000014;
  
  uVar1 = FUN_00802b54();
  if ((int)uVar1 >> 0x1f != extraout_EDX) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  *(uint *)(in_stack_00000014 + -4) = uVar1;
  if (*(int *)(in_stack_00000014 + -4) < 0) {
    *(undefined4 *)(in_stack_00000014 + -4) = 0;
  }
  if (0x25f < *(int *)(in_stack_00000014 + -4)) {
    *(undefined4 *)(in_stack_00000014 + -4) = 0x25f;
  }
  uVar1 = FUN_00802b54();
  if ((int)uVar1 >> 0x1f != extraout_EDX_00) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  *(uint *)(in_stack_00000014 + -8) = uVar1;
  if (*(int *)(in_stack_00000014 + -8) < 0) {
    *(undefined4 *)(in_stack_00000014 + -8) = 0;
  }
  if (0x197 < *(int *)(in_stack_00000014 + -8)) {
    *(undefined4 *)(in_stack_00000014 + -8) = 0x197;
  }
  return;
}

