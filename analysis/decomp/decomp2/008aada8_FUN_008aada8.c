// 008aada8 FUN_008aada8 size=416

undefined1 FUN_008aada8(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int local_1c;
  undefined1 local_9;
  
  local_9 = 1;
  uVar1 = FUN_00802b54();
  if ((int)uVar1 >> 0x1f != extraout_EDX) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  uVar2 = FUN_00802b54();
  if ((int)uVar2 >> 0x1f != extraout_EDX_00) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  if ((int)uVar1 <= (int)uVar2) {
    local_1c = (uVar2 - uVar1) + 1;
    do {
      if (0xc < param_1) {
        thunk_FUN_00802898(param_1);
      }
      FUN_00802b1c();
      if (0xc < param_1) {
        thunk_FUN_00802898(param_1);
      }
      uVar1 = FUN_00802b54();
      if ((int)uVar1 >> 0x1f != extraout_EDX_01) {
        uVar1 = thunk_FUN_00802898(uVar1);
      }
      if (0xc < param_1) {
        thunk_FUN_00802898(param_1);
      }
      FUN_00802b44();
      if (0xc < param_1) {
        thunk_FUN_00802898(param_1);
      }
      uVar2 = FUN_00802b54();
      if ((int)uVar2 >> 0x1f != extraout_EDX_02) {
        uVar2 = thunk_FUN_00802898(uVar2);
      }
      if ((((-1 < (int)uVar1) && (-1 < (int)uVar2)) && ((int)uVar1 < 0x260)) && ((int)uVar2 < 0x198)
         ) {
        uVar3 = (uint)((longlong)(int)uVar2 * 0x260);
        if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 0x260) {
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        uVar4 = uVar3 + uVar1;
        if (SCARRY4(uVar3,uVar1)) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        if (0x3c8ff < uVar4) {
          uVar4 = thunk_FUN_00802898(uVar4);
        }
        if ((&DAT_008c8a54)[uVar4] != -1) {
          local_9 = 0;
        }
      }
      if ((int)uVar1 < 0) {
        local_9 = 0;
      }
      if (0x25f < (int)uVar1) {
        local_9 = 0;
      }
      if ((int)uVar2 < 0) {
        local_9 = 0;
      }
      if (0x197 < (int)uVar2) {
        local_9 = 0;
      }
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  return local_9;
}

