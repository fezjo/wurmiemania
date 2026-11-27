// 008aaf5c FUN_008aaf5c size=307

undefined1
FUN_008aaf5c(uint param_1,undefined4 param_2,undefined4 param_3,double param_4,double param_5)

{
  double dVar1;
  uint uVar2;
  uint uVar3;
  uint extraout_EDX;
  int iVar4;
  int extraout_EDX_00;
  float10 fVar5;
  float10 fVar6;
  uint local_10;
  undefined1 local_9;
  
  local_9 = 0;
  local_10 = 0;
  do {
    if (local_10 != param_1) {
      uVar2 = local_10;
      if (0xc < local_10) {
        uVar2 = thunk_FUN_00802898(local_10);
      }
      if (*(char *)((&DAT_00905370)[uVar2] + 4) != '\0') {
        if (DAT_0092cf94 == 0) {
LAB_008aaff0:
          uVar2 = param_1;
          if (0xc < param_1) {
            uVar2 = thunk_FUN_00802898(param_1);
          }
          fVar5 = (float10)*(double *)((&DAT_00905370)[uVar2] + 0x30);
          uVar2 = local_10;
          if (0xc < local_10) {
            uVar2 = thunk_FUN_00802898(local_10);
          }
          fVar5 = fVar5 - (float10)*(double *)((&DAT_00905370)[uVar2] + 0x30);
          uVar2 = param_1;
          if (0xc < param_1) {
            uVar2 = thunk_FUN_00802898(param_1);
          }
          fVar6 = (float10)*(double *)((&DAT_00905370)[uVar2] + 0x38);
          uVar2 = local_10;
          if (0xc < local_10) {
            uVar2 = thunk_FUN_00802898(local_10);
          }
          fVar6 = fVar6 - (float10)*(double *)((&DAT_00905370)[uVar2] + 0x38);
          dVar1 = (double)SQRT(fVar5 * fVar5 + fVar6 * fVar6);
          if ((param_5 <= dVar1) && (dVar1 <= param_4)) {
            local_9 = 1;
          }
        }
        else if (DAT_0092cf94 == 1) {
          uVar2 = local_10;
          if (0xb < local_10) {
            uVar2 = thunk_FUN_00802898(local_10);
          }
          uVar3 = (uint)((longlong)(int)uVar2 * 3);
          if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 3) {
            uVar3 = thunk_FUN_00802898(uVar3);
          }
          uVar3 = CONCAT31((int3)(uVar3 >> 8),(&DAT_009084d7)[uVar3 * 4]);
          uVar2 = param_1;
          if (0xb < param_1) {
            uVar3 = thunk_FUN_00802898(uVar3);
            uVar2 = extraout_EDX;
          }
          iVar4 = (int)((longlong)(int)uVar2 * 3);
          if ((longlong)iVar4 != (longlong)(int)uVar2 * 3) {
            uVar3 = thunk_FUN_00802898(uVar3);
            iVar4 = extraout_EDX_00;
          }
          if ((char)uVar3 != (&DAT_009084d7)[iVar4 * 4]) goto LAB_008aaff0;
        }
      }
    }
    local_10 = local_10 + 1;
    if (local_10 == 0xc) {
      return local_9;
    }
  } while( true );
}

