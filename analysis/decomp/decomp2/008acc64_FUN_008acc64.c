// 008acc64 FUN_008acc64 size=701

undefined4 FUN_008acc64(uint param_1)

{
  byte bVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  bool bVar8;
  float10 fVar9;
  double local_24;
  byte local_15;
  undefined1 local_9;
  
  uVar4 = DAT_008c8a50;
  uVar3 = DAT_008c8a4c;
  local_9 = 1;
  uVar5 = param_1;
  if (0xc < param_1) {
    uVar5 = thunk_FUN_00802898(param_1);
  }
  local_15 = *(byte *)((&DAT_00905370)[uVar5] + 0x11e1);
  uVar5 = param_1;
  if (0xc < param_1) {
    uVar5 = thunk_FUN_00802898(param_1);
  }
  local_24 = *(double *)((&DAT_00905370)[uVar5] + 0x11e8);
  fVar9 = (float10)local_24;
  uVar5 = (uint)local_15;
  if (0xf < uVar5) {
    uVar5 = thunk_FUN_00802898(uVar5);
  }
  uVar6 = (uint)((longlong)(int)uVar5 * 2);
  if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
    uVar6 = thunk_FUN_00802898(uVar6);
  }
  uVar5 = param_1;
  if (0xc < param_1) {
    uVar6 = thunk_FUN_00802898(uVar6);
    uVar5 = extraout_EDX;
  }
  if (fVar9 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0x10e8 + uVar6 * 8) <
      (float10)(double)CONCAT44(uVar4,uVar3)) {
    do {
      fVar9 = (float10)local_24;
      uVar5 = (uint)local_15;
      if (0xf < uVar5) {
        uVar5 = thunk_FUN_00802898(uVar5);
      }
      uVar6 = (uint)((longlong)(int)uVar5 * 2);
      if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
        uVar6 = thunk_FUN_00802898(uVar6);
      }
      uVar5 = param_1;
      if (0xc < param_1) {
        uVar6 = thunk_FUN_00802898(uVar6);
        uVar5 = extraout_EDX_00;
      }
      local_24 = (double)(fVar9 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0x10e8 + uVar6 * 8))
      ;
      bVar8 = local_15 == 0xff;
      local_15 = local_15 + 1;
      if (bVar8) {
        thunk_FUN_00802898(uVar6);
      }
      fVar9 = (float10)local_24;
      uVar5 = (uint)local_15;
      if (0xf < uVar5) {
        uVar5 = thunk_FUN_00802898(uVar5);
      }
      uVar6 = (uint)((longlong)(int)uVar5 * 2);
      if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
        uVar6 = thunk_FUN_00802898(uVar6);
      }
      uVar5 = param_1;
      if (0xc < param_1) {
        uVar6 = thunk_FUN_00802898(uVar6);
        uVar5 = extraout_EDX_01;
      }
      if ((float10)(double)CONCAT44(uVar4,uVar3) <
          fVar9 + (float10)*(double *)((&DAT_00905370)[uVar5] + 0x10e8 + uVar6 * 8)) break;
      uVar5 = param_1;
      if (0xc < param_1) {
        uVar5 = thunk_FUN_00802898(param_1);
      }
    } while (local_15 < *(byte *)((&DAT_00905370)[uVar5] + 0x11e0));
  }
  uVar5 = param_1;
  if (0xc < param_1) {
    uVar5 = thunk_FUN_00802898(param_1);
  }
  bVar1 = *(byte *)((&DAT_00905370)[uVar5] + 0x11e0);
  iVar7 = CONCAT31((int3)((uint)(&DAT_00905370)[uVar5] >> 8),bVar1);
  if (local_15 < bVar1) {
    uVar5 = (uint)local_15;
    if (0xf < uVar5) {
      uVar5 = thunk_FUN_00802898(uVar5);
    }
    uVar6 = (uint)((longlong)(int)uVar5 * 2);
    if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 2) {
      uVar6 = thunk_FUN_00802898(uVar6);
    }
    uVar5 = param_1;
    if (0xc < param_1) {
      uVar6 = thunk_FUN_00802898(uVar6);
      uVar5 = extraout_EDX_02;
    }
    cVar2 = *(char *)((&DAT_00905370)[uVar5] + 0x10e0 + uVar6 * 8);
    if (cVar2 == '\0') {
      uVar5 = param_1;
      if (0xc < param_1) {
        uVar5 = thunk_FUN_00802898(param_1);
      }
      *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 0;
      uVar5 = param_1;
      if (0xc < param_1) {
        uVar5 = thunk_FUN_00802898(param_1);
      }
      *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 0;
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      iVar7 = (&DAT_00905370)[param_1];
      *(undefined1 *)(iVar7 + 0xf41) = 0;
    }
    else if (cVar2 == '\x01') {
      uVar5 = param_1;
      if (0xc < param_1) {
        uVar5 = thunk_FUN_00802898(param_1);
      }
      *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 1;
      uVar5 = param_1;
      if (0xc < param_1) {
        uVar5 = thunk_FUN_00802898(param_1);
      }
      *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 1;
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      iVar7 = (&DAT_00905370)[param_1];
      *(undefined1 *)(iVar7 + 0xf41) = 0;
    }
    else {
      iVar7 = CONCAT31((int3)(uVar6 >> 8),cVar2 + -2);
      if ((char)(cVar2 + -2) == '\0') {
        uVar5 = param_1;
        if (0xc < param_1) {
          uVar5 = thunk_FUN_00802898(param_1);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf68) = 1;
        uVar5 = param_1;
        if (0xc < param_1) {
          uVar5 = thunk_FUN_00802898(param_1);
        }
        *(undefined1 *)((&DAT_00905370)[uVar5] + 0xf40) = 0;
        if (0xc < param_1) {
          param_1 = thunk_FUN_00802898(param_1);
        }
        iVar7 = (&DAT_00905370)[param_1];
        *(undefined1 *)(iVar7 + 0xf41) = 1;
      }
    }
  }
  else {
    local_9 = 0;
  }
  return CONCAT31((int3)((uint)iVar7 >> 8),local_9);
}

