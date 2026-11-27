// 00876210 FUN_00876210 size=544

void FUN_00876210(int param_1)

{
  switch(*(undefined1 *)(param_1 + 0x34)) {
  case 0:
    break;
  case 1:
    glTexGeni();
    glTexGeni();
    FUN_00876160(param_1);
    glTexGenfv();
    FUN_008761a0(param_1);
    glTexGenfv();
    glEnable();
    glEnable();
    return;
  case 2:
    glTexGeni();
    glTexGeni();
    FUN_00876160(param_1);
    glTexGenfv();
    FUN_008761a0(param_1);
    glTexGenfv();
    glEnable();
    glEnable();
    return;
  case 3:
    glTexGeni();
    glTexGeni();
    glEnable();
    glEnable();
    return;
  case 4:
  case 7:
    if (*PTR_DAT_008c4054 != '\0') {
      glTexGeni();
      glTexGeni();
      glTexGeni();
      glEnable();
      glEnable();
      glEnable();
      return;
    }
    break;
  case 5:
  case 6:
    if (*PTR_DAT_008c4054 != '\0') {
      glTexGeni();
      glTexGeni();
      glTexGeni();
      glEnable();
      glEnable();
      glEnable();
      return;
    }
    break;
  default:
    FUN_00804914("Assertion failure");
  }
  return;
}

