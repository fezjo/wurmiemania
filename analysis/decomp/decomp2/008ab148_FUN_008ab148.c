// 008ab148 FUN_008ab148 size=597

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1
FUN_008ab148(uint param_1,undefined4 param_2,undefined4 param_3,double param_4,double param_5,
            double param_6)

{
  double dVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  uint uVar5;
  uint uVar6;
  uint extraout_EDX;
  int iVar7;
  int extraout_EDX_00;
  float10 in_ST0;
  float10 fVar8;
  float10 fVar9;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 fVar10;
  double local_24;
  uint local_10;
  undefined1 local_9;
  
  local_9 = 0;
  local_10 = 0;
  do {
    if (local_10 != param_1) {
      uVar5 = local_10;
      if (0xc < local_10) {
        uVar5 = thunk_FUN_00802898(local_10);
      }
      if (*(char *)((&DAT_00905370)[uVar5] + 4) != '\0') {
        if (DAT_0092cf94 == 0) {
LAB_008ab1dc:
          uVar5 = param_1;
          if (0xc < param_1) {
            uVar5 = thunk_FUN_00802898(param_1);
          }
          fVar8 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
          uVar5 = local_10;
          if (0xc < local_10) {
            uVar5 = thunk_FUN_00802898(local_10);
          }
          fVar8 = fVar8 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x30);
          uVar5 = param_1;
          if (0xc < param_1) {
            uVar5 = thunk_FUN_00802898(param_1);
          }
          fVar9 = (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
          uVar5 = local_10;
          if (0xc < local_10) {
            uVar5 = thunk_FUN_00802898(local_10);
          }
          fVar9 = fVar9 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x38);
          dVar1 = (double)SQRT(fVar8 * fVar8 + fVar9 * fVar9);
          if ((param_6 <= dVar1) && (dVar1 <= param_5)) {
            fVar8 = in_ST0;
            fVar9 = in_ST1;
            fVar2 = in_ST2;
            fVar3 = in_ST3;
            fVar4 = in_ST4;
            fVar10 = in_ST5;
            if (0xc < local_10) {
              thunk_FUN_00802898(local_10);
              thunk_FUN_00802898(local_10);
              fVar8 = in_ST0;
              fVar9 = in_ST1;
              fVar2 = in_ST2;
              fVar3 = in_ST3;
              fVar4 = in_ST4;
              fVar10 = in_ST5;
              in_ST5 = fVar10;
            }
            in_ST4 = fVar10;
            in_ST3 = fVar4;
            in_ST2 = fVar3;
            in_ST1 = fVar2;
            in_ST0 = fVar9;
            if (0xc < param_1) {
              thunk_FUN_00802898(param_1);
              thunk_FUN_00802898(param_1);
            }
            FUN_0089d7c0();
            uVar5 = param_1;
            if (0xc < param_1) {
              uVar5 = thunk_FUN_00802898(param_1);
            }
            local_24 = (double)(fVar8 - (float10)*(double *)((&DAT_00905370)[uVar5] + 0x40));
            if (local_24 < (double)_DAT_008ab3a0) {
              local_24 = local_24 + (double)_DAT_008ab3a4;
            }
            if ((double)_DAT_008ab3a4 <= local_24) {
              local_24 = local_24 - (double)_DAT_008ab3a4;
            }
            if (local_24 < (double)_DAT_008ab3a0) {
              local_24 = local_24 + (double)_DAT_008ab3a4;
            }
            if ((double)_DAT_008ab3a4 <= local_24) {
              local_24 = local_24 - (double)_DAT_008ab3a4;
            }
            if ((double)_DAT_008ab3a8 < local_24) {
              local_24 = (double)(_DAT_008ab3a4 - (float)local_24);
            }
            if (local_24 < param_4) {
              local_9 = 1;
            }
          }
        }
        else if (DAT_0092cf94 == 1) {
          uVar5 = local_10;
          if (0xb < local_10) {
            uVar5 = thunk_FUN_00802898(local_10);
          }
          uVar6 = (uint)((longlong)(int)uVar5 * 3);
          if ((longlong)(int)uVar6 != (longlong)(int)uVar5 * 3) {
            uVar6 = thunk_FUN_00802898(uVar6);
          }
          uVar6 = CONCAT31((int3)(uVar6 >> 8),(&DAT_009084d7)[uVar6 * 4]);
          uVar5 = param_1;
          if (0xb < param_1) {
            uVar6 = thunk_FUN_00802898(uVar6);
            uVar5 = extraout_EDX;
          }
          iVar7 = (int)((longlong)(int)uVar5 * 3);
          if ((longlong)iVar7 != (longlong)(int)uVar5 * 3) {
            uVar6 = thunk_FUN_00802898(uVar6);
            iVar7 = extraout_EDX_00;
          }
          if ((char)uVar6 != (&DAT_009084d7)[iVar7 * 4]) goto LAB_008ab1dc;
        }
      }
    }
    local_10 = local_10 + 1;
    if (local_10 == 0xc) {
      return local_9;
    }
  } while( true );
}

