// 0089d998 FUN_0089d998 size=1768

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d998(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  uint extraout_EDX_01;
  int iVar5;
  int extraout_EDX_02;
  bool bVar6;
  float10 in_ST0;
  float10 fVar7;
  float10 fVar8;
  int local_18;
  uint local_10;
  uint local_c;
  
  *(undefined4 *)(param_1 + 0x68) = 0;
  *(undefined4 *)(param_1 + 0x6c) = 0x40544000;
  switch(DAT_0090855e) {
  case 0:
    iVar2 = FUN_008b9bd4();
    fVar8 = (_DAT_0089e098 * (float10)*(int *)(param_1 + 0xf24) * (float10)_DAT_0089e0a4) /
            (float10)iVar2;
    FUN_00802b1c();
    *(double *)(param_1 + 8) = (double)(_DAT_0089e0a8 * fVar8 + (float10)_DAT_0089e0b4);
    iVar2 = FUN_008b9bd4();
    fVar8 = (_DAT_0089e098 * (float10)*(int *)(param_1 + 0xf24) * (float10)_DAT_0089e0a4) /
            (float10)iVar2;
    FUN_00802b44();
    *(double *)(param_1 + 0x10) = (double)(_DAT_0089e0b8 * fVar8 + (float10)_DAT_0089e0c4);
    FUN_0089d7c0();
    *(double *)(param_1 + 0x18) = (double)in_ST0;
    if ((double)_DAT_0089e0c8 < *(double *)(param_1 + 0x18)) {
      *(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) - (double)_DAT_0089e0c8;
    }
    if (*(double *)(param_1 + 0x18) < (double)_DAT_0089e0cc) {
      *(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) + (double)_DAT_0089e0c8;
    }
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x18);
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x1c);
    break;
  case 1:
    iVar2 = FUN_008b9bd4();
    fVar8 = (_DAT_0089e098 * (float10)*(int *)(param_1 + 0xf24) * (float10)_DAT_0089e0a4) /
            (float10)iVar2;
    FUN_00802b1c();
    *(double *)(param_1 + 8) = (double)(_DAT_0089e0d0 * fVar8 + (float10)_DAT_0089e0b4);
    iVar2 = FUN_008b9bd4();
    fVar8 = (_DAT_0089e098 * (float10)*(int *)(param_1 + 0xf24) * (float10)_DAT_0089e0a4) /
            (float10)iVar2;
    FUN_00802b44();
    *(double *)(param_1 + 0x10) = (double)(_DAT_0089e0dc * fVar8 + (float10)_DAT_0089e0c4);
    FUN_0089d7c0();
    *(double *)(param_1 + 0x18) = (double)(in_ST0 + (float10)_DAT_0089e0e8);
    if ((double)_DAT_0089e0c8 < *(double *)(param_1 + 0x18)) {
      *(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) - (double)_DAT_0089e0c8;
    }
    if (*(double *)(param_1 + 0x18) < (double)_DAT_0089e0cc) {
      *(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) + (double)_DAT_0089e0c8;
    }
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x18);
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x1c);
    break;
  case 2:
    iVar2 = FUN_008b9bd4();
    fVar8 = (_DAT_0089e098 * (float10)*(int *)(param_1 + 0xf24) * (float10)_DAT_0089e0a4) /
            (float10)iVar2;
    FUN_00802b1c();
    *(double *)(param_1 + 8) = (double)(_DAT_0089e0ec * fVar8 + (float10)_DAT_0089e0b4);
    iVar2 = FUN_008b9bd4();
    fVar8 = (_DAT_0089e098 * (float10)*(int *)(param_1 + 0xf24) * (float10)_DAT_0089e0a4) /
            (float10)iVar2;
    FUN_00802b44();
    *(double *)(param_1 + 0x10) = (double)(_DAT_0089e0f8 * fVar8 + (float10)_DAT_0089e0c4);
    FUN_0089d7c0();
    *(double *)(param_1 + 0x18) = (double)(in_ST0 + (float10)_DAT_0089e104);
    if ((double)_DAT_0089e0c8 < *(double *)(param_1 + 0x18)) {
      *(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) - (double)_DAT_0089e0c8;
    }
    if (*(double *)(param_1 + 0x18) < (double)_DAT_0089e0cc) {
      *(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) + (double)_DAT_0089e0c8;
    }
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x18);
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x1c);
    break;
  case 3:
    iVar2 = FUN_008b9bd4();
    if (iVar2 == 3) {
      uVar3 = *(int *)(param_1 + 0xf24) + 1;
      if (SCARRY4(*(int *)(param_1 + 0xf24),1)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      uVar4 = (uint)((longlong)(int)uVar3 * 0x260);
      if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 0x260) {
        uVar4 = thunk_FUN_00802898(uVar4);
      }
      *(double *)(param_1 + 8) = (double)((float)(int)uVar4 / _DAT_0089e108);
      *(undefined4 *)(param_1 + 0x10) = 0;
      *(undefined4 *)(param_1 + 0x14) = 0x40698000;
    }
    else {
      iVar2 = FUN_008b9bd4();
      if (iVar2 == 2) {
        uVar3 = *(int *)(param_1 + 0xf24) + 1;
        if (SCARRY4(*(int *)(param_1 + 0xf24),1)) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        uVar4 = (uint)((longlong)(int)uVar3 * 0x260);
        if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 0x260) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        *(double *)(param_1 + 8) = (double)((float)(int)uVar4 / _DAT_0089e10c);
        *(undefined4 *)(param_1 + 0x10) = 0;
        *(undefined4 *)(param_1 + 0x14) = 0x40698000;
      }
      else {
        FUN_008b9bd4();
        uVar3 = FUN_00802b60();
        if ((int)uVar3 >> 0x1f != extraout_EDX) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        FUN_008b9bd4();
        local_c = FUN_00802b60();
        if ((int)local_c >> 0x1f != extraout_EDX_00) {
          local_c = thunk_FUN_00802898(local_c);
        }
        uVar1 = FUN_008b9bd4();
        uVar4 = (uint)((longlong)(int)uVar3 * (longlong)(int)uVar3);
        if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * (longlong)(int)uVar3) {
          uVar1 = thunk_FUN_00802898(uVar1);
          uVar4 = extraout_EDX_01;
        }
        if ((uVar1 != uVar4) && (bVar6 = SCARRY4(local_c,1), local_c = local_c + 1, bVar6)) {
          thunk_FUN_00802898(uVar1);
        }
        iVar5 = *(int *)(param_1 + 0xf24) % (int)local_c;
        iVar2 = iVar5 + 1;
        if (SCARRY4(iVar5,1)) {
          thunk_FUN_00802898(*(int *)(param_1 + 0xf24) / (int)local_c);
          iVar2 = extraout_EDX_02;
        }
        uVar4 = (uint)((longlong)iVar2 * 0x260);
        if ((longlong)(int)uVar4 != (longlong)iVar2 * 0x260) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        fVar8 = (float10)(int)uVar4;
        uVar4 = local_c + 1;
        if (SCARRY4(local_c,1)) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        *(double *)(param_1 + 8) = (double)(fVar8 / (float10)(int)uVar4);
        iVar2 = *(int *)(param_1 + 0xf24) / (int)local_c;
        uVar4 = iVar2 + 1;
        if (SCARRY4(iVar2,1)) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        uVar1 = (uint)((longlong)(int)uVar4 * 0x198);
        if ((longlong)(int)uVar1 != (longlong)(int)uVar4 * 0x198) {
          uVar1 = thunk_FUN_00802898(uVar1);
        }
        fVar8 = (float10)(int)uVar1;
        uVar4 = uVar3 + 1;
        if (SCARRY4(uVar3,1)) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        *(double *)(param_1 + 0x10) = (double)(fVar8 / (float10)(int)uVar4);
      }
    }
    iVar2 = FUN_0080317c(0x168);
    *(double *)(param_1 + 0x18) = (double)iVar2;
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x18);
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x1c);
    break;
  case 4:
    do {
      bVar6 = true;
      iVar2 = FUN_0080317c(0x1fc);
      uVar3 = iVar2 + 0x32;
      if (SCARRY4(iVar2,0x32)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      *(double *)(param_1 + 8) = (double)(int)uVar3;
      iVar2 = FUN_0080317c(0x134);
      uVar3 = iVar2 + 0x32;
      if (SCARRY4(iVar2,0x32)) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      *(double *)(param_1 + 0x10) = (double)(int)uVar3;
      if (*(char *)(param_1 + 0x48) != '\0') {
        uVar3 = *(byte *)(param_1 + 0x48) - 1;
        if (SBORROW4((uint)*(byte *)(param_1 + 0x48),1)) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        if (-1 < (int)uVar3) {
          local_18 = uVar3 + 1;
          local_10 = 0;
          do {
            uVar3 = local_10;
            if (0xc < local_10) {
              uVar3 = thunk_FUN_00802898(local_10);
            }
            if (*(char *)((&DAT_00905370)[uVar3] + 4) != '\0') {
              fVar8 = (float10)*(double *)(param_1 + 8);
              uVar3 = local_10;
              if (0xc < local_10) {
                uVar3 = thunk_FUN_00802898(local_10);
              }
              fVar8 = fVar8 - (float10)*(double *)((&DAT_00905370)[uVar3] + 8);
              fVar7 = (float10)*(double *)(param_1 + 0x10);
              uVar3 = local_10;
              if (0xc < local_10) {
                uVar3 = thunk_FUN_00802898(local_10);
              }
              fVar7 = fVar7 - (float10)*(double *)((&DAT_00905370)[uVar3] + 0x10);
              if (SQRT(fVar8 * fVar8 + fVar7 * fVar7) < (float10)_DAT_0089e110) {
                bVar6 = false;
              }
            }
            local_10 = local_10 + 1;
            local_18 = local_18 + -1;
          } while (local_18 != 0);
        }
      }
    } while (!bVar6);
    iVar2 = FUN_0080317c(0x168);
    *(double *)(param_1 + 0x18) = (double)iVar2;
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x18);
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x1c);
    break;
  case 5:
    *(undefined4 *)(param_1 + 8) = 0;
    *(undefined4 *)(param_1 + 0xc) = 0x40300000;
    iVar2 = FUN_008b9bd4();
    uVar3 = iVar2 + 1;
    if (SCARRY4(iVar2,1)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    fVar8 = (float10)(int)uVar3;
    uVar3 = *(int *)(param_1 + 0xf24) + 1;
    if (SCARRY4(*(int *)(param_1 + 0xf24),1)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    uVar4 = (uint)((longlong)(int)uVar3 * 0x198);
    if ((longlong)(int)uVar4 != (longlong)(int)uVar3 * 0x198) {
      uVar4 = thunk_FUN_00802898(uVar4);
    }
    *(double *)(param_1 + 0x10) = (double)((float10)(int)uVar4 / fVar8);
    *(undefined4 *)(param_1 + 0x18) = 0;
    *(undefined4 *)(param_1 + 0x1c) = 0;
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x18);
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x1c);
  }
  *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0xc);
  *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x10);
  *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x14);
  *(double *)(param_1 + 0x18) = *(double *)(param_1 + 0x18) + (double)_DAT_0089e0e8;
  return;
}

