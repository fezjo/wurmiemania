// 00850c14 FUN_00850c14 size=93

void FUN_00850c14(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x57) != '\0') {
    if (*(byte *)(param_1 + 0x5b) < 2) {
      if ((*(char *)(param_1 + 0x5b) == '\x01') ||
         (DAT_00850c78 == (DAT_00850c74 & *(byte *)(param_1 + 0x61)))) {
        iVar1 = FUN_0082c220(*(int *)(param_4 + -4),
                             *(int *)(*(int *)(param_4 + -8) + 0xc) + *(int *)(param_1 + 0x44) +
                             *(int *)(param_1 + 0x4c));
        *(int *)(param_4 + -4) = iVar1;
      }
    }
    else if (*(byte *)(param_1 + 0x5b) == 2) {
      *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + *(int *)(param_1 + 0x4c);
    }
  }
  return;
}

