// 008425bc FUN_008425bc size=26

int FUN_008425bc(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = FUN_00842bd0(param_1);
  while (iVar1 != 0) {
    iVar1 = FUN_00842ba8(iVar1);
    iVar2 = iVar2 + 1;
  }
  return iVar2;
}

