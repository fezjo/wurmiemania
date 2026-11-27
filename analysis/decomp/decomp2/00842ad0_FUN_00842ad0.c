// 00842ad0 FUN_00842ad0 size=39

undefined4 FUN_00842ad0(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  cVar1 = FUN_008425d8(param_1);
  if (cVar1 == '\0') {
    uVar2 = FUN_00842560(param_1);
    if ((char)uVar2 != '\0') {
      uVar2 = FUN_0084260c(param_1);
      return uVar2;
    }
  }
  return *(undefined4 *)(param_1 + 0x20);
}

