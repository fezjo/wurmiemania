// 0086bd38 FUN_0086bd38 size=311

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0086bd38(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  FUN_00805c1c(&DAT_008c85ac,(int)PTR_DAT_0086ae18,1,param_2 + 1);
  iVar1 = 0;
  DAT_008c85b0 = param_2;
  if (-1 < param_2) {
    iVar2 = param_2 + 1;
    do {
      if ((DAT_008c855d == '\0') || (*param_1 != 0x84c1)) {
        *(int *)(DAT_008c85ac + iVar1 * 4) = *param_1;
        iVar1 = iVar1 + 1;
      }
      param_1 = param_1 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (DAT_008c85a0 != 0) {
    DAT_008c85a4 = 5;
    return;
  }
  if (DAT_008c855c != '\x05') {
    DAT_008c855c = '\x05';
    if (*PTR_DAT_008c3ebc == '\0') {
      FUN_00804914("Assertion failure");
    }
    DAT_008c8560 = &LAB_0086ae38;
    DAT_008c8564 = FUN_0086ae6c;
    _DAT_008c8568 = FUN_0086aea0;
    _DAT_008c856c = FUN_0086aed8;
    _DAT_008c8570 = FUN_0086af0c;
    _DAT_008c8574 = &LAB_0086af48;
    _DAT_008c8578 = FUN_0086af7c;
    _DAT_008c857c = &LAB_0086afcc;
    _DAT_008c8580 = FUN_0086b01c;
    _DAT_008c8584 = FUN_0086b06c;
    _DAT_008c8588 = FUN_0086b14c;
    _DAT_008c858c = &LAB_0086b1a0;
    _DAT_008c8590 = FUN_0086b1e8;
    _DAT_008c8594 = FUN_0086b0bc;
    _DAT_008c8598 = FUN_0086b104;
  }
  return;
}

