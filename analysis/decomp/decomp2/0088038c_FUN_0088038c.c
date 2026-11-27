// 0088038c FUN_0088038c size=89

void FUN_0088038c(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  while( true ) {
    iVar2 = FUN_00805a60(*(int *)(param_1 + 0x98));
    if (iVar2 < 1) break;
    iVar2 = FUN_00805a68(*(int *)(param_1 + 0x98));
    puVar1 = (undefined4 *)(*(int *)(param_1 + 0x9c) + iVar2 * 8);
    (*(code *)*puVar1)(puVar1[1],param_1);
    iVar2 = FUN_00805a60(*(int *)(param_1 + 0x98));
    FUN_00805c1c((int *)(param_1 + 0x98),(int)PTR_DAT_0087b2d8,1,iVar2 + -1);
  }
  return;
}

