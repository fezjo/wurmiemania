// 0082c77c FUN_0082c77c size=118

undefined4 FUN_0082c77c(void)

{
  undefined4 uVar1;
  int iVar2;
  int *in_stack_00000004;
  byte in_stack_00000008;
  
  if (DAT_008c5922 == '\0') {
    DAT_008c5900 = (code *)FUN_0082c60c(2,DAT_008c5900,"MonitorFromRect");
    uVar1 = (*DAT_008c5900)();
    return uVar1;
  }
  if ((in_stack_00000008 & 3) == 0) {
    if (in_stack_00000004[2] < 1) {
      return 0;
    }
    if (in_stack_00000004[3] < 1) {
      return 0;
    }
    iVar2 = (*DAT_008c58f8)();
    if (iVar2 <= *in_stack_00000004) {
      return 0;
    }
    iVar2 = (*DAT_008c58f8)();
    if (iVar2 <= in_stack_00000004[1]) {
      return 0;
    }
  }
  return 0x12340042;
}

