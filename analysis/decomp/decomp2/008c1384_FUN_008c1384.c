// 008c1384 FUN_008c1384 size=497

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008c1384(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined1 uVar4;
  float10 in_ST0;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_1c;
  uint local_18;
  double local_14;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x8c1395;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  bVar3 = true;
  puStack_24 = &LAB_008c1575;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00804d40(local_8,(uint *)&DAT_008c158c);
  if (bVar3) {
    local_14 = 9.0;
    _DAT_0092d348 = 1.0;
    _DAT_0092d350 = 1.0;
  }
  else {
    local_14 = 5.0;
    _DAT_0092d348 = 5.0;
    _DAT_0092d350 = 5.0;
    uVar1 = DAT_009054c8 - 1;
    if (SBORROW4(DAT_009054c8,1)) {
      uVar1 = thunk_FUN_00802898(uVar1);
    }
    if (-1 < (int)uVar1) {
      local_1c = uVar1 + 1;
      local_18 = 0;
      do {
        uVar4 = local_18 == 0x3ff;
        uVar1 = local_18;
        if (0x3ff < local_18) {
          uVar1 = thunk_FUN_00802898(local_18);
        }
        uVar2 = (uint)((longlong)(int)uVar1 * 3);
        if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
          uVar2 = thunk_FUN_00802898(uVar2);
        }
        FUN_00804d40((uint *)(&DAT_009054cc)[uVar2],local_8);
        if ((bool)uVar4) {
          FUN_008c12c4(local_8);
          uVar1 = local_18;
          if (0x3ff < local_18) {
            uVar1 = thunk_FUN_00802898(local_18);
          }
          uVar2 = (uint)((longlong)(int)uVar1 * 3);
          if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
            uVar2 = thunk_FUN_00802898(uVar2);
          }
          local_14 = (double)(_DAT_008c1590 * (float10)(int)(&DAT_009054d0)[uVar2] - in_ST0);
          uVar1 = local_18;
          if (0x3ff < local_18) {
            uVar1 = thunk_FUN_00802898(local_18);
          }
          uVar2 = (uint)((longlong)(int)uVar1 * 3);
          if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
            uVar2 = thunk_FUN_00802898(uVar2);
          }
          _DAT_0092d348 = (double)(int)(&DAT_009054d0)[uVar2];
          uVar4 = local_18 == 0x3ff;
          uVar1 = local_18;
          if (0x3ff < local_18) {
            uVar1 = thunk_FUN_00802898(local_18);
          }
          uVar2 = (uint)((longlong)(int)uVar1 * 3);
          if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
            uVar2 = thunk_FUN_00802898(uVar2);
          }
          _DAT_0092d350 = (double)(int)(&DAT_009054d4)[uVar2];
          FUN_00804d40(local_8,(uint *)&DAT_008c15a4);
          if ((bool)uVar4) {
            _DAT_0092d350 = (double)(_DAT_008c15a8 * (float10)_DAT_0092d350);
          }
          FUN_00804d40(local_8,(uint *)&DAT_008c15bc);
          if ((bool)uVar4) {
            _DAT_0092d350 = (double)(_DAT_008c15c0 * (float10)_DAT_0092d350);
          }
          FUN_00804d40(local_8,(uint *)&DAT_008c15d4);
          if ((bool)uVar4) {
            _DAT_0092d350 = (double)(_DAT_008c15d8 * (float10)_DAT_0092d350);
          }
          break;
        }
        local_18 = local_18 + 1;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_008c157c;
  puStack_24 = (undefined1 *)0x8c1574;
  FUN_00804934(&local_8);
  return;
}

