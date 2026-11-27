// 008844c0 FUN_008844c0 size=105

void FUN_008844c0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    iVar1 = FUN_00805a60(*(int *)(param_1 + 0x4c));
    if (iVar1 <= iVar2) {
      return;
    }
    if (param_2 == *(int *)(*(int *)(param_1 + 0x4c) + iVar2 * 4)) break;
    iVar2 = iVar2 + 2;
  }
  for (iVar2 = iVar2 + 2; iVar1 = FUN_00805a60(*(int *)(param_1 + 0x4c)), iVar2 < iVar1;
      iVar2 = iVar2 + 1) {
    *(undefined4 *)(*(int *)(param_1 + 0x4c) + -8 + iVar2 * 4) =
         *(undefined4 *)(*(int *)(param_1 + 0x4c) + iVar2 * 4);
  }
  iVar2 = FUN_00805a60(*(int *)(param_1 + 0x4c));
  FUN_00805c1c((int *)(param_1 + 0x4c),(int)PTR_DAT_00883eb8,1,iVar2 + -2);
  return;
}

