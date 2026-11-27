// 00895360 FUN_00895360 size=145

void FUN_00895360(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int extraout_ECX;
  int extraout_ECX_00;
  int extraout_ECX_01;
  undefined4 extraout_ECX_02;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 extraout_EDX_01;
  bool bVar6;
  RECT *pRVar7;
  RECT local_1c;
  uint local_c;
  int local_8;
  
  uVar1 = *(uint *)(param_4 + -4) & 0x80000001;
  if ((int)uVar1 < 0) {
    uVar1 = (uVar1 - 1 | 0xfffffffe) + 1;
  }
  uVar2 = (uint)((longlong)(int)uVar1 * 8);
  local_8 = param_1;
  if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 8) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  bVar6 = SCARRY4(local_8,3);
  local_8 = local_8 + 3;
  local_c = uVar2;
  if (bVar6) {
    thunk_FUN_00802898(uVar2);
  }
  uVar1 = local_c + 0x18;
  if (SCARRY4(local_c,0x18)) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  pRVar7 = &local_1c;
  uVar2 = local_8 + 1;
  if (SCARRY4(local_8,1)) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  iVar4 = (int)((longlong)(int)uVar2 * 4);
  if ((longlong)iVar4 != (longlong)(int)uVar2 * 4) {
    uVar2 = thunk_FUN_00802898(uVar2);
    iVar4 = extraout_ECX;
  }
  iVar5 = local_c + 4;
  if (SCARRY4(local_c,4)) {
    thunk_FUN_00802898(uVar2);
    iVar4 = extraout_ECX_00;
    iVar5 = extraout_EDX;
  }
  uVar2 = (uint)((longlong)local_8 * 4);
  if ((longlong)(int)uVar2 != (longlong)local_8 * 4) {
    uVar2 = thunk_FUN_00802898(uVar2);
    iVar4 = extraout_ECX_01;
    iVar5 = extraout_EDX_00;
  }
  FUN_00817c74(uVar2,iVar5,iVar4,&pRVar7->left,uVar1);
  pRVar7 = &local_1c;
  piVar3 = (int *)FUN_0082a298(DAT_0092d18c,extraout_EDX_01,extraout_ECX_02);
  FUN_008259b8(piVar3,pRVar7);
  return;
}

