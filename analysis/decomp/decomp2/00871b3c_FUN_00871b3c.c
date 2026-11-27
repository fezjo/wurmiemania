// 00871b3c FUN_00871b3c size=84

void FUN_00871b3c(int param_1)

{
  byte *pbVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  
  puVar2 = FUN_0086d35c();
  iVar3 = *(int *)(param_1 + 0x10);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 3;
  }
  iVar3 = iVar3 >> 2;
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      pbVar1 = (byte *)(*(int *)(param_1 + 4) + iVar4 * 4);
      pbVar1[3] = puVar2[((uint)*pbVar1 + (uint)pbVar1[1] + (uint)pbVar1[2]) / 3];
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}

