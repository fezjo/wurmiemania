// 0086bab8 FUN_0086bab8 size=237

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0086bab8(void)

{
  if (DAT_008c855d != '\0') {
    FUN_0086b940();
    return;
  }
  if (DAT_008c85a0 == 0) {
    if (DAT_008c855c != '\x04') {
      DAT_008c855c = '\x04';
      if (*PTR_DAT_008c3ebc == '\0') {
        FUN_00804914("Assertion failure");
      }
      DAT_008c8560 = FUN_0086b230;
      DAT_008c8564 = FUN_0086b24c;
      _DAT_008c8568 = &LAB_0086b268;
      _DAT_008c856c = &LAB_0086b288;
      _DAT_008c8570 = &LAB_0086b2a4;
      _DAT_008c8574 = &LAB_0086b2c8;
      _DAT_008c8578 = &LAB_0086b2e4;
      _DAT_008c857c = FUN_0086b318;
      _DAT_008c8580 = FUN_0086b34c;
      _DAT_008c8584 = FUN_0086b380;
      _DAT_008c8588 = FUN_0086b40c;
      _DAT_008c858c = FUN_0086b444;
      _DAT_008c8590 = FUN_0086b470;
      _DAT_008c8594 = FUN_0086b3b4;
      _DAT_008c8598 = FUN_0086b3e0;
    }
  }
  else {
    DAT_008c85a4 = 4;
  }
  return;
}

