// 00852c88 FUN_00852c88 size=66

void FUN_00852c88(int *param_1,uint param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  char cVar1;
  
  cVar1 = (char)param_2;
  if ((*(byte *)(param_1 + 0xbd) & 1) == 0) {
    if ((cVar1 != '\0') && (cVar1 != *(char *)((int)param_1 + 0x57))) {
      FUN_00853dc0(param_1);
      param_3 = extraout_ECX;
    }
    FUN_00839fcc(param_1,param_2,param_3);
  }
  else {
    if (cVar1 == '\0') {
      *(byte *)(param_1 + 0xbd) = *(byte *)(param_1 + 0xbd) & 0xfd;
      return;
    }
    *(byte *)(param_1 + 0xbd) = *(byte *)(param_1 + 0xbd) | 2;
  }
  return;
}

