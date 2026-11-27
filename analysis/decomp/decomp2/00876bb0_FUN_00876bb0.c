// 00876bb0 FUN_00876bb0 size=266

undefined4 FUN_00876bb0(int param_1)

{
  byte bVar1;
  bool bVar2;
  char cVar3;
  undefined4 uVar4;
  
  bVar1 = *(byte *)(param_1 + 0x1e);
  if (bVar1 == 0) {
    if (DAT_008c37e4 == 0) {
      bVar1 = 2;
    }
    else {
      bVar1 = DAT_008c37e4;
    }
  }
  if (*PTR_DAT_008c3e08 == '\0') {
    cVar3 = '\x01';
  }
  else {
    cVar3 = *(char *)(param_1 + 0x48);
    if (cVar3 == '\0') {
      if (DAT_008c37e8 == '\0') {
        cVar3 = '\x01';
      }
      else {
        cVar3 = DAT_008c37e8;
      }
    }
  }
  bVar2 = FUN_00876ba4(param_1);
  if (bVar2) {
    cVar3 = '\x01';
  }
  if (cVar3 == '\x01') {
    uVar4 = *(undefined4 *)((uint)bVar1 * 4 + 0x8c3810);
  }
  else {
    if (cVar3 == '\x02') {
      glHint();
    }
    else if (cVar3 == '\x03') {
      glHint();
    }
    else if (cVar3 == '\x04') {
      glHint();
    }
    else {
      FUN_00804914("Assertion failure");
    }
    uVar4 = *(undefined4 *)(&DAT_008c383c + (uint)bVar1 * 4);
  }
  bVar2 = FUN_00876ba4(param_1);
  if ((bVar2) && (*PTR_DAT_008c3b4c == '\0')) {
    if (bVar1 == 10) {
      uVar4 = 0x888a;
    }
    else if (bVar1 == 0xb) {
      uVar4 = 0x888b;
    }
  }
  return uVar4;
}

