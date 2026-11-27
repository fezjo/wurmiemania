// 00820b78 FUN_00820b78 size=22

undefined4 FUN_00820b78(int param_1,int param_2)

{
  undefined4 in_ECX;
  
  while( true ) {
    if (param_1 == 0) {
      return 0;
    }
    if (param_2 == param_1) break;
    param_1 = *(int *)(param_1 + 4);
  }
  return CONCAT31((int3)((uint)in_ECX >> 8),1);
}

