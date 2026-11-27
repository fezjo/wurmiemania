// 00809138 FUN_00809138 size=45

undefined * FUN_00809138(undefined *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00804bf4((int)param_1);
  if (iVar1 == 0) {
    return (undefined *)0x0;
  }
  while (uVar2 = FUN_0080cd68(param_1,iVar1), (char)uVar2 == '\x02') {
    iVar1 = iVar1 + -1;
  }
  return param_1 + iVar1 + -1;
}

