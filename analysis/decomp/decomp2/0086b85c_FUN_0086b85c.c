// 0086b85c FUN_0086b85c size=124

void FUN_0086b85c(void)

{
  int iVar1;
  
  DAT_008c85a0 = DAT_008c85a0 + -1;
  if ((DAT_008c85a0 == 0) && (DAT_008c85a4 != DAT_008c855c)) {
    switch(DAT_008c85a4) {
    default:
      FUN_00804914("Assertion failure");
      break;
    case '\x01':
      FUN_0086b940();
      break;
    case '\x02':
      FUN_0086b9fc();
      break;
    case '\x03':
      FUN_0086bbf8();
      break;
    case '\x04':
      FUN_0086bab8();
      break;
    case '\x05':
      iVar1 = FUN_00805a68((int)DAT_008c85ac);
      FUN_0086bd38(DAT_008c85ac,iVar1);
    }
  }
  return;
}

