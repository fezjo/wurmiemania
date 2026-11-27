// 008ab3ac FUN_008ab3ac size=408

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_008ab3ac(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint extraout_EDX;
  int iVar3;
  int extraout_EDX_00;
  float10 fVar4;
  uint local_10;
  undefined1 local_9;
  
  local_9 = 0;
  local_10 = 0;
  do {
    if (local_10 != param_1) {
      uVar1 = local_10;
      if (0xc < local_10) {
        uVar1 = thunk_FUN_00802898(local_10);
      }
      if (*(char *)((&DAT_00905370)[uVar1] + 4) != '\0') {
        if (DAT_0092cf94 == 0) {
LAB_008ab440:
          uVar1 = param_1;
          if (0xc < param_1) {
            uVar1 = thunk_FUN_00802898(param_1);
          }
          fVar4 = (float10)*(double *)((&DAT_00905370)[uVar1] + 0x30);
          uVar1 = local_10;
          if (0xc < local_10) {
            uVar1 = thunk_FUN_00802898(local_10);
          }
          if ((float10)_DAT_008ab544 <=
              ABS(fVar4 - (float10)*(double *)((&DAT_00905370)[uVar1] + 0x30))) {
LAB_008ab4b6:
            uVar1 = param_1;
            if (0xc < param_1) {
              uVar1 = thunk_FUN_00802898(param_1);
            }
            fVar4 = (float10)*(double *)((&DAT_00905370)[uVar1] + 0x30);
            uVar1 = local_10;
            if (0xc < local_10) {
              uVar1 = thunk_FUN_00802898(local_10);
            }
            if (ABS(fVar4 - (float10)*(double *)((&DAT_00905370)[uVar1] + 0x30)) <
                (float10)_DAT_008ab548) {
              uVar1 = param_1;
              if (0xc < param_1) {
                uVar1 = thunk_FUN_00802898(param_1);
              }
              fVar4 = (float10)*(double *)((&DAT_00905370)[uVar1] + 0x38);
              uVar1 = local_10;
              if (0xc < local_10) {
                uVar1 = thunk_FUN_00802898(local_10);
              }
              if (ABS(fVar4 - (float10)*(double *)((&DAT_00905370)[uVar1] + 0x38)) <
                  (float10)_DAT_008ab544) goto LAB_008ab52c;
            }
          }
          else {
            uVar1 = param_1;
            if (0xc < param_1) {
              uVar1 = thunk_FUN_00802898(param_1);
            }
            fVar4 = (float10)*(double *)((&DAT_00905370)[uVar1] + 0x38);
            uVar1 = local_10;
            if (0xc < local_10) {
              uVar1 = thunk_FUN_00802898(local_10);
            }
            if ((float10)_DAT_008ab548 <=
                ABS(fVar4 - (float10)*(double *)((&DAT_00905370)[uVar1] + 0x38))) goto LAB_008ab4b6;
LAB_008ab52c:
            local_9 = 1;
          }
        }
        else if (DAT_0092cf94 == 1) {
          uVar1 = local_10;
          if (0xb < local_10) {
            uVar1 = thunk_FUN_00802898(local_10);
          }
          uVar2 = (uint)((longlong)(int)uVar1 * 3);
          if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
            uVar2 = thunk_FUN_00802898(uVar2);
          }
          uVar2 = CONCAT31((int3)(uVar2 >> 8),(&DAT_009084d7)[uVar2 * 4]);
          uVar1 = param_1;
          if (0xb < param_1) {
            uVar2 = thunk_FUN_00802898(uVar2);
            uVar1 = extraout_EDX;
          }
          iVar3 = (int)((longlong)(int)uVar1 * 3);
          if ((longlong)iVar3 != (longlong)(int)uVar1 * 3) {
            uVar2 = thunk_FUN_00802898(uVar2);
            iVar3 = extraout_EDX_00;
          }
          if ((char)uVar2 != (&DAT_009084d7)[iVar3 * 4]) goto LAB_008ab440;
        }
      }
    }
    local_10 = local_10 + 1;
    if (local_10 == 0xc) {
      return local_9;
    }
  } while( true );
}

