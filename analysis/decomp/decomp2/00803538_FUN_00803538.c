// 00803538 FUN_00803538 size=95

void FUN_00803538(uint param_1,int param_2,char *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char acStack_25 [21];
  int local_10;
  
  local_10 = param_2;
  uVar1 = (param_1 ^ (int)param_1 >> 0x1f) - ((int)param_1 >> 0x1f);
  iVar4 = 0;
  do {
    iVar3 = iVar4;
    uVar2 = uVar1 / 10;
    acStack_25[iVar3 + 1] = (char)(uVar1 % 10) + '0';
    iVar4 = iVar3 + 1;
    uVar1 = uVar2;
  } while (uVar2 != 0);
  if ((int)param_1 < 0) {
    acStack_25[iVar3 + 2] = '-';
    iVar4 = iVar3 + 2;
  }
  *param_3 = (char)iVar4;
  pcVar5 = param_3 + 1;
  if (0xff < local_10) {
    local_10 = 0xff;
  }
  iVar3 = local_10 - iVar4;
  if (iVar3 != 0 && iVar4 <= local_10) {
    *param_3 = *param_3 + (char)iVar3;
    for (; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pcVar5 = ' ';
      pcVar5 = pcVar5 + 1;
    }
  }
  do {
    *pcVar5 = acStack_25[iVar4];
    pcVar5 = pcVar5 + 1;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return;
}

