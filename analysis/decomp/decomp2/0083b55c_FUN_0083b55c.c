// 0083b55c FUN_0083b55c size=47

undefined4 FUN_0083b55c(void)

{
  int iVar1;
  int in_stack_00000004;
  
  iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x20);
  if (iVar1 == 0) {
    return CONCAT31((int3)((uint)*(int *)(in_stack_00000004 + -8) >> 8),
                    *(undefined1 *)(*(int *)(in_stack_00000004 + -8) + 0x5e));
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),
                  *(char *)(iVar1 + 0x5e) != *(char *)(*(int *)(in_stack_00000004 + -8) + 0x5e));
}

