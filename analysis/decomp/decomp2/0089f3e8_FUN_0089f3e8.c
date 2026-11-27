// 0089f3e8 FUN_0089f3e8 size=124

void FUN_0089f3e8(uint param_1,int *param_2)

{
  uint uVar1;
  int *piVar2;
  uint extraout_EDX;
  bool bVar3;
  uint local_10;
  
  local_10 = 0xffffffff;
  uVar1 = param_1;
  do {
    bVar3 = SCARRY4(local_10,1);
    local_10 = local_10 + 1;
    if (bVar3) {
      thunk_FUN_00802898(uVar1);
    }
    if (local_10 == 0xff) break;
    uVar1 = local_10;
    if (0xff < local_10) {
      uVar1 = thunk_FUN_00802898(local_10);
    }
    uVar1 = (uint)(byte)(&DAT_00908570)[uVar1 * 8];
  } while (uVar1 != param_1);
  piVar2 = param_2;
  uVar1 = local_10;
  if (0xff < local_10) {
    piVar2 = (int *)thunk_FUN_00802898((uint)param_2);
    uVar1 = extraout_EDX;
  }
  FUN_00804988(piVar2,*(undefined4 **)(&DAT_00908574 + uVar1 * 8));
  if (local_10 == 0xff) {
    FUN_00804988(param_2,(undefined4 *)&DAT_0089f46c);
  }
  return;
}

