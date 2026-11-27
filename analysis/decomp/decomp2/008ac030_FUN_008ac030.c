// 008ac030 FUN_008ac030 size=485

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008ac030(uint param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint extraout_ECX;
  uint extraout_EDX;
  int iVar5;
  int extraout_EDX_00;
  int extraout_EDX_01;
  uint extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  float10 fVar6;
  int local_14;
  uint local_c;
  
  iVar2 = FUN_0080317c(0xe);
  if (-1 < iVar2) {
    local_14 = iVar2 + 1;
    local_c = 0;
    do {
      uVar3 = FUN_0080317c(3);
      if (0xff < uVar3) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      uVar4 = local_c;
      if (0xf < local_c) {
        uVar3 = thunk_FUN_00802898(uVar3);
        uVar4 = extraout_EDX;
      }
      iVar5 = (int)((longlong)(int)uVar4 * 2);
      if ((longlong)iVar5 != (longlong)(int)uVar4 * 2) {
        uVar3 = thunk_FUN_00802898(uVar3);
        iVar5 = extraout_EDX_00;
      }
      uVar4 = param_1;
      if (0xc < param_1) {
        uVar3 = thunk_FUN_00802898(uVar3);
        uVar4 = extraout_ECX;
        iVar5 = extraout_EDX_01;
      }
      *(char *)((&DAT_00905370)[uVar4] + 0x10e0 + iVar5 * 8) = (char)uVar3;
      uVar3 = local_c;
      if (0xf < local_c) {
        uVar3 = thunk_FUN_00802898(local_c);
      }
      uVar4 = (uint)((longlong)(int)uVar3 * 2);
      if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
        uVar4 = thunk_FUN_00802898(uVar4);
      }
      uVar3 = param_1;
      if (0xc < param_1) {
        uVar4 = thunk_FUN_00802898(uVar4);
        uVar3 = extraout_EDX_02;
      }
      cVar1 = *(char *)((&DAT_00905370)[uVar3] + 0x10e0 + uVar4 * 8);
      if (cVar1 == '\0') {
        iVar5 = FUN_0080317c(0x50);
        uVar3 = iVar5 + 1;
        if (SCARRY4(iVar5,1)) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        fVar6 = (float10)(int)uVar3 / (float10)_DAT_008ac218;
        uVar3 = local_c;
        if (0xf < local_c) {
          uVar3 = thunk_FUN_00802898(local_c);
        }
        uVar4 = (uint)((longlong)(int)uVar3 * 2);
        if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        uVar3 = param_1;
        if (0xc < param_1) {
          uVar4 = thunk_FUN_00802898(uVar4);
          uVar3 = extraout_EDX_03;
        }
        *(double *)((&DAT_00905370)[uVar3] + 0x10e8 + uVar4 * 8) = (double)fVar6;
      }
      else if ((byte)(cVar1 - 1U) < 2) {
        iVar5 = FUN_0080317c(0x28);
        uVar3 = iVar5 + 1;
        if (SCARRY4(iVar5,1)) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        fVar6 = (float10)(int)uVar3 / (float10)_DAT_008ac218;
        uVar3 = local_c;
        if (0xf < local_c) {
          uVar3 = thunk_FUN_00802898(local_c);
        }
        uVar4 = (uint)((longlong)(int)uVar3 * 2);
        if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 2) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        uVar3 = param_1;
        if (0xc < param_1) {
          uVar4 = thunk_FUN_00802898(uVar4);
          uVar3 = extraout_EDX_04;
        }
        *(double *)((&DAT_00905370)[uVar3] + 0x10e8 + uVar4 * 8) = (double)fVar6;
      }
      local_c = local_c + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  uVar3 = iVar2 + 1;
  if (SCARRY4(iVar2,1)) {
    uVar3 = thunk_FUN_00802898(uVar3);
  }
  if (0xff < uVar3) {
    uVar3 = thunk_FUN_00802898(uVar3);
  }
  uVar4 = param_1;
  if (0xc < param_1) {
    uVar3 = thunk_FUN_00802898(uVar3);
    uVar4 = extraout_EDX_05;
  }
  *(char *)((&DAT_00905370)[uVar4] + 0x11e0) = (char)uVar3;
  uVar3 = param_1;
  if (0xc < param_1) {
    uVar3 = thunk_FUN_00802898(param_1);
  }
  iVar2 = (&DAT_00905370)[uVar3];
  *(undefined4 *)(iVar2 + 0x11e8) = DAT_008c8a4c;
  *(undefined4 *)(iVar2 + 0x11ec) = DAT_008c8a50;
  if (0xc < param_1) {
    param_1 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[param_1] + 0x11e1) = 0;
  return;
}

