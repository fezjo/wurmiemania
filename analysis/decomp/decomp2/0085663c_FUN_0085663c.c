// 0085663c FUN_0085663c size=45

undefined4 FUN_0085663c(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  
  if ((param_1 == (int *)0x0) ||
     (uVar1 = FUN_00803d80(param_1,*(undefined4 *)(*(int *)(param_4 + -4) + 8),param_3),
     (char)uVar1 == '\0')) {
    return 0;
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

