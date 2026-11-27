// 008af3f8 FUN_008af3f8 size=299

undefined4 FUN_008af3f8(uint param_1,char param_2)

{
  uint uVar1;
  uint uVar2;
  undefined3 uVar3;
  undefined1 local_a;
  
  uVar1 = param_1;
  if (0xb < param_1) {
    uVar1 = thunk_FUN_00802898(param_1);
  }
  uVar2 = (uint)((longlong)(int)uVar1 * 3);
  if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  uVar3 = (undefined3)(uVar2 >> 8);
  if ((&DAT_009084cc)[uVar2 * 4] == '\x02') {
    local_a = 0;
    if (param_2 == '\0') {
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      local_a = (&DAT_009053a4)[*(byte *)((&DAT_00905370)[param_1] + 0x56)];
      uVar3 = 0;
    }
    else if (param_2 == '\x01') {
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      local_a = (&DAT_009053a4)[*(byte *)((&DAT_00905370)[param_1] + 0x57)];
      uVar3 = 0;
    }
    else if (param_2 == '\x02') {
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      local_a = (&DAT_009053a4)[*(byte *)((&DAT_00905370)[param_1] + 0x58)];
      uVar3 = 0;
    }
  }
  else {
    local_a = 0;
    if (param_2 == '\0') {
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      local_a = *(undefined1 *)((&DAT_00905370)[param_1] + 0xf43);
      uVar3 = (undefined3)((uint)(&DAT_00905370)[param_1] >> 8);
    }
    else if (param_2 == '\x01') {
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      local_a = *(undefined1 *)((&DAT_00905370)[param_1] + 0xf44);
      uVar3 = (undefined3)((uint)(&DAT_00905370)[param_1] >> 8);
    }
    else if (param_2 == '\x02') {
      if (0xc < param_1) {
        param_1 = thunk_FUN_00802898(param_1);
      }
      local_a = *(undefined1 *)((&DAT_00905370)[param_1] + 0xf45);
      uVar3 = (undefined3)((uint)(&DAT_00905370)[param_1] >> 8);
    }
  }
  return CONCAT31(uVar3,local_a);
}

