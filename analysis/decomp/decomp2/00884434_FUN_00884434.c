// 00884434 FUN_00884434 size=73

void FUN_00884434(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_00805a60(*(int *)(param_1 + 0x4c));
  FUN_00805c1c((int *)(param_1 + 0x4c),(int)PTR_DAT_00883eb8,1,iVar1 + 2);
  *(undefined4 *)(*(int *)(param_1 + 0x4c) + -4 + iVar1 * 4) = param_2;
  *(undefined4 *)(*(int *)(param_1 + 0x4c) + iVar1 * 4) = param_3;
  *(undefined4 *)(*(int *)(param_1 + 0x4c) + 4 + iVar1 * 4) = 0;
  return;
}

