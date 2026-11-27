// 00896d34 FUN_00896d34 size=1

void FUN_00896d34(int param_1)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar4;
  int extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar5;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar6;
  
  piVar1 = FUN_0088c65c((int *)PTR_DAT_0088c4e8,'\x01',*(int *)(*(int *)(param_1 + 0x2f8) + 0x48),
                        *(int *)(*(int *)(param_1 + 0x2f8) + 0x4c));
  uVar5 = extraout_ECX;
  uVar6 = extraout_EDX;
  if (DAT_00908d80 != '\0') {
    FUN_0088c890((int)piVar1,extraout_EDX,extraout_ECX,1.0);
    FUN_0088c858((int)piVar1,0xffff00,extraout_ECX_00);
    uVar2 = DAT_00908d70 + DAT_00908d78;
    if (SCARRY4(DAT_00908d70,DAT_00908d78)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SBORROW4(uVar2,4)) {
      thunk_FUN_00802898(uVar2 - 4);
    }
    uVar2 = DAT_00908d74 + 4;
    if (SCARRY4(DAT_00908d74,4)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SCARRY4(DAT_00908d74,4)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SCARRY4(DAT_00908d70,4)) {
      thunk_FUN_00802898(uVar2);
    }
    FUN_0088c8f4((int)piVar1);
    uVar2 = DAT_00908d70 + DAT_00908d78;
    if (SCARRY4(DAT_00908d70,DAT_00908d78)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SBORROW4(uVar2,4)) {
      thunk_FUN_00802898(uVar2 - 4);
    }
    uVar2 = DAT_00908d74 + DAT_00908d7c;
    if (SCARRY4(DAT_00908d74,DAT_00908d7c)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    uVar3 = uVar2 - 4;
    if (SBORROW4(uVar2,4)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    iVar4 = DAT_00908d74 + DAT_00908d7c;
    if (SCARRY4(DAT_00908d74,DAT_00908d7c)) {
      uVar3 = thunk_FUN_00802898(uVar3);
      iVar4 = extraout_ECX_01;
    }
    if (SBORROW4(iVar4,4)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    if (SCARRY4(DAT_00908d70,4)) {
      thunk_FUN_00802898(uVar3);
    }
    FUN_0088c8f4((int)piVar1);
    if (SCARRY4(DAT_00908d70,4)) {
      thunk_FUN_00802898(DAT_00908d70 + 4);
    }
    uVar2 = DAT_00908d74 + DAT_00908d7c;
    if (SCARRY4(DAT_00908d74,DAT_00908d7c)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    uVar3 = uVar2 - 4;
    if (SBORROW4(uVar2,4)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    if (SCARRY4(DAT_00908d74,4)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    if (SCARRY4(DAT_00908d70,4)) {
      thunk_FUN_00802898(uVar3);
    }
    FUN_0088c8f4((int)piVar1);
    uVar2 = DAT_00908d70 + DAT_00908d78;
    if (SCARRY4(DAT_00908d70,DAT_00908d78)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SBORROW4(uVar2,4)) {
      thunk_FUN_00802898(uVar2 - 4);
    }
    uVar2 = DAT_00908d74 + DAT_00908d7c;
    if (SCARRY4(DAT_00908d74,DAT_00908d7c)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    uVar3 = uVar2 - 4;
    if (SBORROW4(uVar2,4)) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    uVar2 = uVar3 + 1;
    if (SCARRY4(uVar3,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SCARRY4(DAT_00908d74,4)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    iVar4 = DAT_00908d70 + DAT_00908d78;
    if (SCARRY4(DAT_00908d70,DAT_00908d78)) {
      uVar2 = thunk_FUN_00802898(uVar2);
      iVar4 = extraout_EDX_00;
    }
    if (SBORROW4(iVar4,4)) {
      thunk_FUN_00802898(uVar2);
    }
    FUN_0088c8f4((int)piVar1);
    uVar5 = extraout_ECX_02;
    uVar6 = extraout_EDX_01;
  }
  if ((DAT_00905354 == 'd') && (-1 < DAT_00908f20)) {
    FUN_0088c890((int)piVar1,uVar6,uVar5,1.0);
    FUN_0088c858((int)piVar1,0xff00,extraout_ECX_03);
    uVar2 = (uint)((longlong)DAT_00908f24 * 0x59);
    if ((longlong)(int)uVar2 != (longlong)DAT_00908f24 * 0x59) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SCARRY4((int)uVar2 / DAT_00908f20,0x117)) {
      thunk_FUN_00802898((int)uVar2 / DAT_00908f20 + 0x117);
    }
    FUN_0088c8f4((int)piVar1);
    FUN_0088c858((int)piVar1,0xa000,extraout_ECX_04);
    uVar2 = (uint)((longlong)DAT_00908f24 * 0x59);
    if ((longlong)(int)uVar2 != (longlong)DAT_00908f24 * 0x59) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (SCARRY4((int)uVar2 / DAT_00908f20,0x117)) {
      thunk_FUN_00802898((int)uVar2 / DAT_00908f20 + 0x117);
    }
    FUN_0088c8f4((int)piVar1);
  }
  FUN_00803b84(piVar1);
  return;
}

