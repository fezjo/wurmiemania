// 008bf610 FUN_008bf610 size=215

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008bf610(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  iVar1 = FUN_0080317c(0x40);
  iVar2 = FUN_0080317c(0x40);
  uVar3 = (uint)((longlong)iVar2 * 0x100);
  if ((longlong)(int)uVar3 != (longlong)iVar2 * 0x100) {
    uVar3 = thunk_FUN_00802898(uVar3);
  }
  if (SCARRY4(iVar1,uVar3)) {
    thunk_FUN_00802898(uVar3);
  }
  iVar2 = FUN_0080317c(0x40);
  uVar4 = (uint)((longlong)iVar2 * 0x10000);
  if ((longlong)(int)uVar4 != (longlong)iVar2 * 0x10000) {
    uVar4 = thunk_FUN_00802898(uVar4);
  }
  if (SCARRY4(iVar1 + uVar3,uVar4)) {
    thunk_FUN_00802898(uVar4);
  }
  DAT_0092d0e4 = iVar1 + uVar3 + uVar4;
  iVar1 = FUN_0080317c(0xa0);
  uVar3 = iVar1 + 5;
  if (SCARRY4(iVar1,5)) {
    uVar3 = thunk_FUN_00802898(uVar3);
  }
  _DAT_0092d0e8 = uVar3;
  iVar1 = FUN_0080317c(0x78);
  uVar3 = iVar1 + 5;
  if (SCARRY4(iVar1,5)) {
    uVar3 = thunk_FUN_00802898(uVar3);
  }
  _DAT_0092d0ec = uVar3;
  iVar1 = FUN_0080317c(100);
  uVar3 = iVar1 + 0x14;
  if (SCARRY4(iVar1,0x14)) {
    uVar3 = thunk_FUN_00802898(uVar3);
  }
  DAT_0092d0f0 = uVar3;
  iVar1 = FUN_0080317c(0x50);
  uVar3 = iVar1 + 0x14;
  if (SCARRY4(iVar1,0x14)) {
    uVar3 = thunk_FUN_00802898(uVar3);
  }
  DAT_0092d0f4 = uVar3;
  DAT_0092d0f8 = FUN_0080317c(2);
  DAT_0092d0fc = FUN_0080317c(2);
  return;
}

