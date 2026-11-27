// 00868c54 FUN_00868c54 size=44

int FUN_00868c54(int param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == *(int *)(param_1 + 0x10)) {
    FUN_00868de4(param_1,*(int *)(param_1 + 0x10) + *(int *)(param_1 + 0x14));
  }
  *(undefined4 *)(*(int *)(param_1 + 8) + iVar1 * 4) = param_2;
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  return iVar1;
}

