// 008453c4 FUN_008453c4 size=217

void FUN_008453c4(undefined4 param_1,char param_2)

{
  int iVar1;
  
  if ((PTR_DAT_008c4104[0xc] != '\0') && (param_2 != '\x03')) {
    if (param_2 == '\0') {
      FUN_008453a8();
    }
    else {
      FUN_008453a8();
      if (DAT_008c2c38 != 0) {
        iVar1 = (*DAT_008c5b94)();
        if (iVar1 != 0) {
          (*DAT_008c5b9c)();
          if (param_2 == '\x01') {
            (*DAT_008c5ba4)();
          }
          else if (param_2 == '\x02') {
            (*DAT_008c5ba4)();
          }
          else {
            (*DAT_008c5ba4)();
            (*DAT_008c5b9c)();
          }
          (*DAT_008c5ba0)();
          (*DAT_008c5b98)();
        }
      }
    }
  }
  return;
}

