// 008952bc FUN_008952bc size=163

void FUN_008952bc(uint param_1,int param_2,undefined4 param_3,int param_4)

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
  int local_c;
  int local_8;
  
  local_8 = param_1 + 3;
  local_c = param_2;
  if (SCARRY4(param_1,3)) {
    thunk_FUN_00802898(param_1);
  }
  uVar1 = *(uint *)(param_4 + -4) & 0x80000001;
  if ((int)uVar1 < 0) {
    uVar1 = (uVar1 - 1 | 0xfffffffe) + 1;
  }
  uVar2 = (uint)((longlong)(int)uVar1 * 2);
  if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 2) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  bVar6 = SCARRY4(local_c,uVar2);
  local_c = local_c + uVar2;
  if (bVar6) {
    thunk_FUN_00802898(uVar2);
  }
  uVar1 = local_c + 1;
  if (SCARRY4(local_c,1)) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  uVar2 = (uint)((longlong)(int)uVar1 * 4);
  if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 4) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  pRVar7 = &local_1c;
  uVar1 = local_8 + 1;
  if (SCARRY4(local_8,1)) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  iVar4 = (int)((longlong)(int)uVar1 * 4);
  if ((longlong)iVar4 != (longlong)(int)uVar1 * 4) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar4 = extraout_ECX;
  }
  iVar5 = (int)((longlong)local_c * 4);
  if ((longlong)iVar5 != (longlong)local_c * 4) {
    thunk_FUN_00802898(uVar1);
    iVar4 = extraout_ECX_00;
    iVar5 = extraout_EDX;
  }
  uVar1 = (uint)((longlong)local_8 * 4);
  if ((longlong)(int)uVar1 != (longlong)local_8 * 4) {
    uVar1 = thunk_FUN_00802898(uVar1);
    iVar4 = extraout_ECX_01;
    iVar5 = extraout_EDX_00;
  }
  FUN_00817c74(uVar1,iVar5,iVar4,&pRVar7->left,uVar2);
  pRVar7 = &local_1c;
  piVar3 = (int *)FUN_0082a298(DAT_0092d18c,extraout_EDX_01,extraout_ECX_02);
  FUN_008259b8(piVar3,pRVar7);
  return;
}

