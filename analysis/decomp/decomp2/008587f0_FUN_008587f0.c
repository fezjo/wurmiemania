// 008587f0 FUN_008587f0 size=87

undefined4 FUN_008587f0(int param_1,int *param_2)

{
  if ((*param_2 == DAT_008c5be8) || (*param_2 == 0x1a)) {
    if (*(char *)(param_1 + 0x59) != '\0') {
      SetThreadLocale(0x400);
      FUN_0080d488();
    }
    if (*(char *)(param_1 + 0x5a) != '\0') {
      FUN_008577ac(DAT_008c5be0);
    }
    if (*param_2 == DAT_008c5be8) {
      FUN_00857df4(DAT_008c5be0);
    }
  }
  return 0;
}

