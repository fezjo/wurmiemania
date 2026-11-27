// 00842928 FUN_00842928 size=48

undefined4 FUN_00842928(void)

{
  int iVar1;
  int iVar2;
  int in_stack_00000004;
  
  iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x14);
  while( true ) {
    if (iVar1 == 0) {
      return 0;
    }
    iVar2 = FUN_00842ba8(iVar1);
    if (iVar2 != 0) break;
    iVar1 = *(int *)(iVar1 + 0x14);
  }
  return 1;
}

