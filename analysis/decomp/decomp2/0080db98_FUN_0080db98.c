// 0080db98 FUN_0080db98 size=63

undefined4 * FUN_0080db98(int param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  DWORD DVar4;
  
  uVar2 = FUN_0080daf8();
  puVar1 = *(undefined4 **)(param_1 + 4 + (uVar2 & 0xff) * 4);
  while( true ) {
    if (puVar1 == (undefined4 *)0x0) {
      return (undefined4 *)0x0;
    }
    iVar3 = FUN_0080da98(puVar1 + 2,0x7fffffff);
    if (iVar3 != 0x7fffffff) break;
    puVar1 = (undefined4 *)*puVar1;
  }
  DVar4 = GetCurrentThreadId();
  puVar1[1] = DVar4;
  return puVar1;
}

