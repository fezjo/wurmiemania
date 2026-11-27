// 0080bda0 FUN_0080bda0 size=58

undefined4 FUN_0080bda0(void)

{
  int iVar1;
  char *in_stack_00000004;
  
  iVar1 = 1;
  while( true ) {
    if (*(int *)(&DAT_008c574c + iVar1 * 4) == 0) {
      FUN_00804b2c((int *)(&DAT_008c574c + iVar1 * 4),in_stack_00000004);
      return 1;
    }
    if (iVar1 == 7) break;
    iVar1 = iVar1 + 1;
  }
  return 0;
}

