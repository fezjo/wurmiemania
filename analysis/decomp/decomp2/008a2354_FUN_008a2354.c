// 008a2354 FUN_008a2354 size=980

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a2354(uint param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint uVar4;
  float10 fVar5;
  uint local_c;
  
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0x1251) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0x1250) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0x11f4) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  (**(code **)(**(int **)((&DAT_00905370)[uVar2] + 0x11f0) + 0x3c))
            (*(int **)((&DAT_00905370)[uVar2] + 0x11f0),0);
  local_c = 0;
  do {
    uVar2 = local_c;
    if (6 < local_c) {
      uVar2 = thunk_FUN_00802898(local_c);
    }
    uVar4 = param_1;
    if (0xc < param_1) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar4 = extraout_EDX;
    }
    piVar1 = *(int **)((&DAT_00905370)[uVar4] + 0xa4 + uVar2 * 4);
    (**(code **)(*piVar1 + 0x3c))(piVar1,0);
    uVar2 = local_c;
    if (6 < local_c) {
      uVar2 = thunk_FUN_00802898(local_c);
    }
    uVar4 = param_1;
    if (0xc < param_1) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar4 = extraout_EDX_00;
    }
    *(undefined1 *)((&DAT_00905370)[uVar4] + 0x168 + uVar2) = 0;
    local_c = local_c + 1;
  } while (local_c != 7);
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0x179) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf43) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf40) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf44) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf41) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf45) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf42) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  iVar3 = (&DAT_00905370)[uVar2];
  *(undefined4 *)(iVar3 + 0xf48) = DAT_008c8a4c;
  *(undefined4 *)(iVar3 + 0xf4c) = DAT_008c8a50;
  uVar2 = FUN_00802b54();
  iVar3 = FUN_0080317c(uVar2);
  fVar5 = (float10)_DAT_008a2730 / (float10)_DAT_00905368 + (float10)iVar3 / (float10)_DAT_008a272c;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(double *)((&DAT_00905370)[uVar2] + 0xf50) = (double)fVar5;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  iVar3 = (&DAT_00905370)[uVar2];
  *(undefined4 *)(iVar3 + 0xf58) = DAT_008c8a4c;
  *(undefined4 *)(iVar3 + 0xf5c) = DAT_008c8a50;
  uVar2 = FUN_00802b54();
  iVar3 = FUN_0080317c(uVar2);
  fVar5 = (float10)_DAT_008a2730 / (float10)_DAT_00905368 + (float10)iVar3 / (float10)_DAT_008a272c;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(double *)((&DAT_00905370)[uVar2] + 0xf60) = (double)fVar5;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf68) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf69) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf80) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf6a) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf81) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf82) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf83) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xf84) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 4000) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xfa1) = 0;
  uVar2 = param_1;
  if (0xc < param_1) {
    uVar2 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[uVar2] + 0xfb8) = 0;
  if (0xc < param_1) {
    param_1 = thunk_FUN_00802898(param_1);
  }
  *(undefined1 *)((&DAT_00905370)[param_1] + 0xfd0) = 0;
  return;
}

