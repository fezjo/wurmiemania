// 0083fd1c FUN_0083fd1c size=45

void FUN_0083fd1c(int *param_1)

{
  if ((*(char *)((int)param_1 + 0x57) == '\0') && (param_1[0xc] != 0)) {
    FUN_0083d378(param_1,'\0');
  }
  if (((*(byte *)(param_1 + 7) & 0x10) == 0) || ((*(byte *)((int)param_1 + 0x51) & 4) != 0)) {
    FUN_0083df7c(param_1);
  }
  return;
}

