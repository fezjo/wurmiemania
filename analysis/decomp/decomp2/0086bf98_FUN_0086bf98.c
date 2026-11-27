// 0086bf98 FUN_0086bf98 size=131

uint FUN_0086bf98(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  if (DAT_008c85a0 < 1) {
    cVar1 = DAT_008c855c;
  }
  else {
    cVar1 = DAT_008c85a4;
  }
  uVar4 = 0;
  if (cVar1 == '\x02') {
    uVar4 = 1;
  }
  else if (cVar1 == '\x03') {
    uVar4 = 3;
  }
  else if (cVar1 == '\x04') {
    uVar4 = 2;
  }
  else if (cVar1 == '\x05') {
    iVar2 = DAT_008c85b0 + 1;
    iVar3 = 0;
    do {
      uVar4 = uVar4 | 1 << ((char)*(undefined4 *)(DAT_008c85ac + iVar3 * 4) + 0x40U & 0x1f);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  else {
    FUN_00804914("Assertion failure");
  }
  return uVar4;
}

