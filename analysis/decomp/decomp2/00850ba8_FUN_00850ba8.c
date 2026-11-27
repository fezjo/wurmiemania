// 00850ba8 FUN_00850ba8 size=99

void FUN_00850ba8(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0x57) != '\0') {
    cVar1 = *(char *)(param_1 + 0x5b);
    if ((cVar1 == '\0') || (cVar1 == '\x03')) {
      if ((*(char *)(param_1 + 0x5b) == '\x03') ||
         (DAT_00850c10 == (DAT_00850c0c & *(byte *)(param_1 + 0x61)))) {
        iVar2 = FUN_0082c220(*(int *)(param_4 + -4),
                             *(int *)(*(int *)(param_4 + -8) + 0xc) + *(int *)(param_1 + 0x40) +
                             *(int *)(param_1 + 0x48));
        *(int *)(param_4 + -4) = iVar2;
      }
    }
    else if (cVar1 == '\x04') {
      *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + *(int *)(param_1 + 0x48);
    }
  }
  return;
}

