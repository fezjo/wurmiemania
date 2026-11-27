// 00882400 FUN_00882400 size=98

void FUN_00882400(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte bVar5;
  
  bVar5 = 0;
  iVar1 = FUN_00805a68(*(int *)(param_1 + 0xa8));
  if (iVar1 < 0) {
    FUN_00804914("Unbalanced PopModelViewMatrix");
  }
  puVar3 = (undefined4 *)(*(int *)(param_1 + 0xa8) + iVar1 * 0x40);
  puVar4 = (undefined4 *)(param_1 + 0x68);
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
    puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
  }
  FUN_00805c1c((int *)(param_1 + 0xa8),(int)PTR_DAT_0087c1dc,1,iVar1);
  return;
}

