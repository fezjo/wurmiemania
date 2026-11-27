// 00854ac0 FUN_00854ac0 size=80

void FUN_00854ac0(int param_1,undefined4 param_2)

{
  HANDLE pvVar1;
  
  if ((*(char *)(param_1 + 0x22e) != '\0') && (*(int *)(param_1 + 0x220) != 0)) {
    FUN_0083b254(*(int *)(param_1 + 0x220),0xb004,0,param_2);
  }
  if (*(char *)(param_1 + 0x22f) == '\x02') {
    pvVar1 = FUN_008536d8(param_1);
    if (pvVar1 != (HANDLE)0x0) {
      pvVar1 = FUN_008536d8(param_1);
      FUN_00854ac0((int)pvVar1,param_2);
    }
  }
  return;
}

