// 00831bbc FUN_00831bbc size=64

undefined4 FUN_00831bbc(int param_1,uint param_2)

{
  undefined4 uVar1;
  
  if ((*(char *)(param_1 + 6) != '\0') && (*(int *)(param_1 + 8 + (param_2 & 0xff) * 4) == 0)) {
    uVar1 = (**(code **)PTR_DAT_008c3c6c)();
    *(undefined4 *)(param_1 + 8 + (param_2 & 0x7f) * 4) = uVar1;
  }
  return *(undefined4 *)(param_1 + 8 + (param_2 & 0xff) * 4);
}

