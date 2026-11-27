// 00853608 FUN_00853608 size=55

void FUN_00853608(int param_1,char param_2)

{
  char cVar1;
  
  if (param_2 != *(char *)(param_1 + 0x229)) {
    *(char *)(param_1 + 0x229) = param_2;
    if ((param_2 == '\x02') || (param_2 == '\x05')) {
      cVar1 = '\x01';
    }
    else {
      cVar1 = '\0';
    }
    FUN_00851894(param_1,cVar1);
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      FUN_0083de28(param_1);
    }
  }
  return;
}

