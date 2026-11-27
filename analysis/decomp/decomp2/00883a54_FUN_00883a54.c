// 00883a54 FUN_00883a54 size=37

void FUN_00883a54(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  char cVar1;
  
  cVar1 = (char)param_2;
  if (cVar1 != *(char *)(param_1 + 0x60)) {
    if (*(char *)(param_1 + 0x60) != '\0') {
      FUN_00883414(param_1);
      param_3 = extraout_ECX;
      param_2 = extraout_EDX;
    }
    *(char *)(param_1 + 0x60) = cVar1;
    FUN_008838fc(param_1,param_2,param_3);
  }
  return;
}

