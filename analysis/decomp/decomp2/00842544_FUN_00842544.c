// 00842544 FUN_00842544 size=27

int FUN_00842544(int param_1)

{
  char cVar1;
  
  while( true ) {
    if (param_1 == 0) {
      return 0;
    }
    cVar1 = FUN_008425d8(param_1);
    if (cVar1 != '\0') break;
    param_1 = *(int *)(param_1 + 0xc);
  }
  return param_1;
}

