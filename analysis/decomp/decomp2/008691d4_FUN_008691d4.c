// 008691d4 FUN_008691d4 size=25

undefined4 FUN_008691d4(int param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0xc) < 1) {
    return 0;
  }
  uVar1 = *(undefined4 *)(*(int *)(param_1 + 8) + -4 + *(int *)(param_1 + 0xc) * 4);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
  return uVar1;
}

