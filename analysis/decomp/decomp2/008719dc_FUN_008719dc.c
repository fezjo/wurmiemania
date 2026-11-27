// 008719dc FUN_008719dc size=71

void FUN_008719dc(int param_1)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0x10);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 3;
  }
  iVar2 = iVar2 >> 2;
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      pbVar1 = (byte *)(*(int *)(param_1 + 4) + iVar3 * 4);
      pbVar1[3] = (byte)(((uint)*pbVar1 + (uint)pbVar1[1] + (uint)pbVar1[2]) / 3);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

