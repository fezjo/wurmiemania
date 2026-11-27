// 00801fe8 FUN_00801fe8 size=43

undefined4 FUN_00801fe8(int param_1)

{
  undefined4 uVar1;
  uint local_c [2];
  
  FUN_0080183c(param_1 + 4,(int *)local_c);
  if ((local_c[0] == 0) || (uVar1 = FUN_00801f5c(local_c), (char)uVar1 == '\0')) {
    return 0;
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

