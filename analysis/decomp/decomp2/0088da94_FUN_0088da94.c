// 0088da94 FUN_0088da94 size=184

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088da94(void)

{
  int iVar1;
  int in_stack_00000004;
  
  iVar1 = FUN_00804bf4(*(int *)(in_stack_00000004 + -4));
  if (0 < iVar1) {
    do {
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if ((*(char *)(in_stack_00000004 + 0x14) != '\0') &&
     (*(char *)(in_stack_00000004 + 0x14) != '\x02')) {
    FUN_00861854();
  }
  return;
}

