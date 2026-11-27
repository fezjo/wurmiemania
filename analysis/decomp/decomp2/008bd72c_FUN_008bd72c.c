// 008bd72c FUN_008bd72c size=264

/* WARNING: Removing unreachable block (ram,0x008bd801) */
/* WARNING: Removing unreachable block (ram,0x008bd81c) */

uint FUN_008bd72c(uint param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar4 = param_1 & 0x800000ff;
  if ((int)uVar4 < 0) {
    uVar4 = (uVar4 - 1 | 0xffffff00) + 1;
  }
  if (0xff < uVar4) {
    uVar4 = thunk_FUN_00802898(uVar4);
  }
  uVar5 = param_1;
  if ((int)param_1 < 0) {
    uVar5 = param_1 + 0xff;
  }
  uVar5 = (int)uVar5 >> 8 & 0x800000ff;
  if ((int)uVar5 < 0) {
    uVar5 = (uVar5 - 1 | 0xffffff00) + 1;
  }
  if (0xff < uVar5) {
    uVar5 = thunk_FUN_00802898(uVar5);
  }
  if ((int)param_1 < 0) {
    param_1 = param_1 + 0xffff;
  }
  uVar6 = (int)param_1 >> 0x10 & 0x800000ff;
  if ((int)uVar6 < 0) {
    uVar6 = (uVar6 - 1 | 0xffffff00) + 1;
  }
  if (0xff < uVar6) {
    uVar6 = thunk_FUN_00802898(uVar6);
  }
  uVar4 = uVar4 >> 1 & 0x7f;
  bVar1 = (byte)uVar4;
  if (0xff < uVar4) {
    bVar1 = thunk_FUN_00802898(uVar4);
  }
  uVar4 = uVar5 >> 1 & 0x7f;
  bVar2 = (byte)uVar4;
  if (0xff < uVar4) {
    bVar2 = thunk_FUN_00802898(uVar4);
  }
  uVar4 = uVar6 >> 1 & 0x7f;
  bVar3 = (byte)uVar4;
  if (0xff < uVar4) {
    bVar3 = thunk_FUN_00802898(uVar4);
  }
  uVar4 = (uint)CONCAT11(bVar2,bVar1);
  if (SCARRY4((uint)bVar1,(uint)bVar2 * 0x100)) {
    uVar4 = thunk_FUN_00802898(uVar4);
  }
  uVar5 = uVar4 + (uint)bVar3 * 0x10000;
  if (SCARRY4(uVar4,(uint)bVar3 * 0x10000)) {
    uVar5 = thunk_FUN_00802898(uVar5);
  }
  return uVar5;
}

