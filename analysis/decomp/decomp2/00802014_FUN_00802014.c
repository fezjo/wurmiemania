// 00802014 FUN_00802014 size=49

undefined4 FUN_00802014(LPVOID param_1,int param_2)

{
  undefined4 uVar1;
  uint local_10 [2];
  
  FUN_008018cc(param_1,param_2 + 4,(int *)local_10);
  if ((local_10[0] == 0) || (uVar1 = FUN_00801f5c(local_10), (char)uVar1 == '\0')) {
    return 0;
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

