// 008069c0 FUN_008069c0 size=68

void FUN_008069c0(void)

{
  SIZE_T SVar1;
  LPVOID lpTlsValue;
  
  SVar1 = FUN_008069b8();
  if (SVar1 != 0) {
    if (_tls_index == 0xffffffff) {
      FUN_00804908(0xe2);
    }
    lpTlsValue = (LPVOID)FUN_008069ac(SVar1);
    if (lpTlsValue == (LPVOID)0x0) {
      FUN_00804908(0xe2);
    }
    else {
      TlsSetValue(_tls_index,lpTlsValue);
    }
  }
  return;
}

