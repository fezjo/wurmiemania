// 00818ce4 FUN_00818ce4 size=36

undefined1 FUN_00818ce4(undefined4 param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  if (DAT_008c584c == (code *)0x0) {
    iVar2 = FUN_00818ca4(param_1);
    return iVar2 == 0;
  }
  uVar1 = (*DAT_008c584c)(param_1);
  return uVar1;
}

