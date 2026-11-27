// 008ab090 FUN_008ab090 size=174

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_008ab090(uint param_1,undefined4 param_2,undefined4 param_3,double param_4)

{
  double dVar1;
  float10 fVar2;
  uint uVar3;
  float10 fVar4;
  bool local_9;
  
  uVar3 = param_1;
  if (0xc < param_1) {
    uVar3 = thunk_FUN_00802898(param_1);
  }
  dVar1 = *(double *)((&DAT_00905370)[uVar3] + 0x30);
  uVar3 = param_1;
  if (0xc < param_1) {
    uVar3 = thunk_FUN_00802898(param_1);
  }
  local_9 = *(double *)((&DAT_00905370)[uVar3] + 0x38) < param_4 || dVar1 < param_4;
  fVar4 = (float10)_DAT_008ab140 - (float10)param_4;
  uVar3 = param_1;
  if (0xc < param_1) {
    uVar3 = thunk_FUN_00802898(param_1);
  }
  if (fVar4 < (float10)*(double *)((&DAT_00905370)[uVar3] + 0x30)) {
    local_9 = true;
  }
  fVar4 = (float10)_DAT_008ab144 - (float10)param_4;
  if (0xc < param_1) {
    param_1 = thunk_FUN_00802898(param_1);
  }
  fVar2 = (float10)*(double *)((&DAT_00905370)[param_1] + 0x38);
  if (fVar4 < fVar2 != 0) {
    local_9 = true;
  }
  return CONCAT31((int3)(CONCAT22((short)((uint)(&DAT_00905370)[param_1] >> 0x10),
                                  (ushort)(fVar4 < fVar2) << 8 |
                                  (ushort)(NAN(fVar4) || NAN(fVar2)) << 10 |
                                  (ushort)(fVar4 == fVar2) << 0xe) >> 8),local_9);
}

