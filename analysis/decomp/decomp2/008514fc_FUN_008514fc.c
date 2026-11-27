// 008514fc FUN_008514fc size=279

void FUN_008514fc(int param_1)

{
  int iVar1;
  uint uVar2;
  
  *(undefined4 *)(param_1 + 0x14) = 0;
  if (*(char *)(param_1 + 0x1c) != '\0') {
    iVar1 = FUN_00850e10(param_1);
    iVar1 = *(int *)(param_1 + 0x10) - iVar1;
    *(int *)(param_1 + 0x14) = iVar1;
    if (iVar1 < 0) {
      *(undefined4 *)(param_1 + 0x14) = 0;
    }
  }
  FUN_00850e10(param_1);
  FUN_008513f4();
  *(undefined1 *)(param_1 + 0x44) = 0;
  FUN_00840888(*(int **)(param_1 + 4));
  (**(code **)PTR_DAT_008c3e90)();
  FUN_00851278(param_1,*(int *)(param_1 + 0xc));
  iVar1 = FUN_00850e10(param_1);
  uVar2 = (iVar1 * 9) / 10;
  *(short *)(param_1 + 10) = (short)uVar2;
  if (*(char *)(param_1 + 0x1f) != '\0') {
    *(short *)(param_1 + 8) = (short)((uVar2 & 0xffff) / 10);
  }
  return;
}

