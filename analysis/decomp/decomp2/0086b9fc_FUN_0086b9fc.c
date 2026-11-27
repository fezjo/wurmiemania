// 0086b9fc FUN_0086b9fc size=188

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0086b9fc(void)

{
  if (DAT_008c85a0 != 0) {
    DAT_008c85a4 = 2;
    return;
  }
  if (DAT_008c855c != '\x02') {
    DAT_008c855c = '\x02';
    DAT_008c8560 = glTexCoord2f;
    DAT_008c8564 = glTexCoord2fv;
    _DAT_008c8568 = glTexCoord3f;
    _DAT_008c856c = glTexCoord3fv;
    _DAT_008c8570 = glTexCoord4f;
    _DAT_008c8574 = glTexCoord4fv;
    _DAT_008c8578 = glTexGenf;
    _DAT_008c857c = glTexGenfv;
    _DAT_008c8580 = glTexGeni;
    _DAT_008c8584 = glTexGeniv;
    _DAT_008c8588 = glTexCoordPointer;
    _DAT_008c858c = glEnableClientState;
    _DAT_008c8590 = glDisableClientState;
    _DAT_008c8594 = glEnable;
    _DAT_008c8598 = glDisable;
  }
  return;
}

