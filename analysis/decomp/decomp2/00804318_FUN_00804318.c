// 00804318 FUN_00804318 size=54

undefined4 FUN_00804318(void)

{
  int iVar1;
  code *extraout_ECX;
  undefined4 *in_stack_00000004;
  int in_stack_00000008;
  
  if ((in_stack_00000004[1] & 6) != 0) {
    iVar1 = *(int *)(in_stack_00000008 + 4);
    *(undefined4 *)(in_stack_00000008 + 4) = 0x804348;
    FUN_00804000(in_stack_00000004,in_stack_00000008,(char *)(iVar1 + 5));
    (*extraout_ECX)();
  }
  return 1;
}

