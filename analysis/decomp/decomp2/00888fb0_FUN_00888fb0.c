// 00888fb0 FUN_00888fb0 size=95

void FUN_00888fb0(int param_1)

{
  if ((*(char *)(param_1 + 0x18) != '\0') && (*PTR_DAT_008c3ca0 != '\0')) {
    (**(code **)PTR_DAT_008c3b24)();
    (**(code **)PTR_DAT_008c3b24)();
    (**(code **)PTR_DAT_008c3b24)();
    FUN_0086cd78(*(int *)(param_1 + 0x28));
    (**(code **)PTR_DAT_008c3cd4)();
  }
  return;
}

