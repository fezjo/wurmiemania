// 0086a018 FUN_0086a018 size=46

void FUN_0086a018(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0xc)) {
    if ((*(byte *)(param_1 + 0x18) & 1) != 0) {
      *(byte *)(param_1 + 0x18) = *(byte *)(param_1 + 0x18) & 0xfe;
      *(undefined4 *)(param_1 + 0x1c) = 0;
    }
    FUN_0080277c((int *)(param_1 + 0x1c),param_2 * *(int *)(param_1 + 0x20));
    *(int *)(param_1 + 0xc) = param_2;
  }
  return;
}

