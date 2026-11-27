// 00806a04 FUN_00806a04 size=64

LPVOID FUN_00806a04(void)

{
  LPVOID pvVar1;
  int in_FS_OFFSET;
  
  if (DAT_008c5660 == '\0') {
    return *(LPVOID *)(*(int *)(in_FS_OFFSET + 0x2c) + _tls_index * 4);
  }
  pvVar1 = TlsGetValue(_tls_index);
  if (pvVar1 != (LPVOID)0x0) {
    return pvVar1;
  }
  FUN_008069c0();
  pvVar1 = TlsGetValue(_tls_index);
  if (pvVar1 == (LPVOID)0x0) {
    return DAT_008c566c;
  }
  return pvVar1;
}

