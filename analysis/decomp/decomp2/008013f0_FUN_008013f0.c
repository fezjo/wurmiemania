// 008013f0 FUN_008013f0 size=79

undefined4 * FUN_008013f0(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  if (DAT_008c55e4 == (undefined4 *)0x0) {
    puVar2 = LocalAlloc(0,0x644);
    if (puVar2 == (undefined4 *)0x0) {
      return (undefined4 *)0x0;
    }
    *puVar2 = DAT_008c55e0;
    iVar3 = 0;
    DAT_008c55e0 = puVar2;
    do {
      piVar1 = puVar2 + iVar3 * 4 + 1;
      *piVar1 = (int)DAT_008c55e4;
      iVar3 = iVar3 + 1;
      DAT_008c55e4 = piVar1;
    } while (iVar3 != 100);
  }
  puVar2 = DAT_008c55e4;
  DAT_008c55e4 = (int *)*DAT_008c55e4;
  return puVar2;
}

