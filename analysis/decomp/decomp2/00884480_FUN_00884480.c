// 00884480 FUN_00884480 size=62

void FUN_00884480(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    iVar1 = FUN_00805a60(*(int *)(param_1 + 0x4c));
    if (iVar1 <= iVar2) {
      FUN_00884434(param_1,param_2,param_3);
      return;
    }
    if (param_2 == *(int *)(*(int *)(param_1 + 0x4c) + iVar2 * 4)) break;
    iVar2 = iVar2 + 2;
  }
  *(undefined4 *)(*(int *)(param_1 + 0x4c) + 4 + iVar2 * 4) = param_3;
  return;
}

