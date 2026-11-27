// 0080a698 FUN_0080a698 size=17

WORD FUN_0080a698(void)

{
  _SYSTEMTIME local_10;
  
  GetLocalTime(&local_10);
  return local_10.wYear;
}

