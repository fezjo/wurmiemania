// 008427b8 FUN_008427b8 size=167

void FUN_008427b8(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = FUN_008425bc(param_1);
  if ((iVar1 != 0) && (*(char *)(param_1 + 0x10) != '\0')) {
    iVar1 = FUN_00842bd0(param_1);
    if (*(char *)(param_1 + 0x10) == '\x01') {
      iVar4 = FUN_00842708(param_1,'\x01');
    }
    else if (*(char *)(param_1 + 0x10) == '\x02') {
      iVar4 = FUN_00842708(param_1,'\x02');
    }
    else {
      iVar4 = 0;
    }
    iVar2 = FUN_008425bc(param_1);
    for (; iVar1 != 0; iVar1 = FUN_00842ba8(iVar1)) {
      if (*(int *)(iVar1 + 0xc) == 0) {
        FUN_00842af8(iVar1,iVar4);
      }
      else {
        iVar3 = FUN_0084260c(iVar1);
        FUN_00842af8(iVar1,iVar3 + iVar4 / iVar2);
      }
      FUN_00842958(iVar1);
    }
  }
  return;
}

