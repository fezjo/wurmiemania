// 0080284c FUN_0080284c size=74

void FUN_0080284c(uint param_1,undefined4 param_2)

{
  LPVOID pvVar1;
  uint uVar2;
  
  uVar2 = param_1 & 0xffffff7f;
  if (DAT_008c5008 != (code *)0x0) {
    (*DAT_008c5008)(uVar2,param_2);
  }
  if ((byte)uVar2 == 0) {
    pvVar1 = FUN_00806a04();
    uVar2 = *(uint *)((int)pvVar1 + 4);
  }
  else if ((byte)uVar2 < 0x19) {
    uVar2 = (uint)(byte)(&DAT_008c2050)[param_1 & 0x7f];
  }
  FUN_00802840(uVar2 & 0xff,param_2);
  return;
}

