// 0080470c FUN_0080470c size=90

void FUN_0080470c(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0x10;
  iVar1 = DAT_008c2000;
  do {
    s_Runtime_error_at_00000000_008c209c[uVar2 & 0xff] = (char)(iVar1 % 10) + '0';
    iVar1 = iVar1 / 10;
    uVar2 = uVar2 - 1;
  } while (iVar1 != 0);
  uVar3 = 0x1c;
  uVar2 = DAT_008c2004;
  do {
    s_Runtime_error_at_00000000_008c209c[uVar3 & 0xff] = (&DAT_008c20bc)[uVar2 & 0xf];
    uVar2 = uVar2 >> 4;
    uVar3 = uVar3 - 1;
  } while (uVar2 != 0);
  return;
}

