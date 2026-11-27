// 008385d0 FUN_008385d0 size=114

undefined1 FUN_008385d0(void)

{
  char cVar1;
  undefined1 uVar2;
  int in_stack_00000004;
  
  uVar2 = *(int *)(DAT_008c5b5c + 4) != 0;
  if ((*(char *)(in_stack_00000004 + -1) != '\0') && (DAT_008c5b78 == '\x02')) {
    cVar1 = (**(code **)(*DAT_008c5b58 + 0x54))();
    if ((cVar1 == '\0') && (DAT_008c5b58[0x28] != 0)) {
      if ((int *)DAT_008c5b58[0x28] != (int *)0x0) {
        uVar2 = FUN_00803d80((int *)DAT_008c5b58[0x28],*(undefined4 *)(DAT_008c5b5c + 4),
                             DAT_008c5b58);
      }
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}

