// 008036bc FUN_008036bc size=11

void FUN_008036bc(byte *param_1,byte *param_2,char param_3)

{
  byte bVar1;
  
  do {
    bVar1 = *param_2;
    param_2 = param_2 + 1;
    *param_1 = *param_1 | bVar1;
    param_1 = param_1 + 1;
    param_3 = param_3 + -1;
  } while (param_3 != '\0');
  return;
}

