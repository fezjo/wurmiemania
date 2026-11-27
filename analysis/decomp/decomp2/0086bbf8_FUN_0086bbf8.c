// 0086bbf8 FUN_0086bbf8 size=237

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0086bbf8(void)

{
  if (DAT_008c855d != '\0') {
    FUN_0086b9fc();
    return;
  }
  if (DAT_008c85a0 == 0) {
    if (DAT_008c855c != '\x03') {
      DAT_008c855c = '\x03';
      if (*PTR_DAT_008c3ebc == '\0') {
        FUN_00804914("Assertion failure");
      }
      DAT_008c8560 = FUN_0086b49c;
      DAT_008c8564 = &LAB_0086b4c4;
      _DAT_008c8568 = &LAB_0086b4e8;
      _DAT_008c856c = FUN_0086b514;
      _DAT_008c8570 = &LAB_0086b538;
      _DAT_008c8574 = &LAB_0086b56c;
      _DAT_008c8578 = &LAB_0086b590;
      _DAT_008c857c = &LAB_0086b5d4;
      _DAT_008c8580 = &LAB_0086b618;
      _DAT_008c8584 = &LAB_0086b65c;
      _DAT_008c8588 = FUN_0086b708;
      _DAT_008c858c = &LAB_0086b754;
      _DAT_008c8590 = FUN_0086b788;
      _DAT_008c8594 = &LAB_0086b6a0;
      _DAT_008c8598 = FUN_0086b6d4;
    }
  }
  else {
    DAT_008c85a4 = 3;
  }
  return;
}

