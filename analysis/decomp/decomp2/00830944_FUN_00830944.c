// 00830944 FUN_00830944 size=300

void FUN_00830944(int *param_1,LPRECT param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int dy;
  
  iVar1 = FUN_0082819c(param_1[0x5a]);
  iVar2 = FUN_008281b4(param_1[0x5a]);
  iVar3 = FUN_00839ac0(param_1);
  iVar4 = FUN_00839b04(param_1);
  if (((char)param_1[0x5e] != '\0') ||
     ((*(char *)((int)param_1 + 0x17d) != '\0' && ((iVar3 < iVar1 || (iVar4 < iVar2)))))) {
    if ((*(char *)((int)param_1 + 0x17d) == '\0') || ((iVar1 < 1 || (iVar2 < 1)))) {
      iVar1 = iVar3;
      iVar2 = iVar4;
    }
    else if (iVar2 < iVar1) {
      iVar2 = FUN_00802b60();
      iVar1 = iVar3;
      if (iVar4 < iVar2) {
        iVar1 = FUN_00802b60();
        iVar2 = iVar4;
      }
    }
    else {
      iVar1 = FUN_00802b60();
      iVar2 = iVar4;
      if (iVar3 < iVar1) {
        iVar2 = FUN_00802b60();
        iVar1 = iVar3;
      }
    }
  }
  param_2->left = 0;
  param_2->top = 0;
  param_2->right = iVar1;
  param_2->bottom = iVar2;
  if (*(char *)((int)param_1 + 0x179) != '\0') {
    dy = iVar4 - iVar2 >> 1;
    if (dy < 0) {
      dy = dy + (uint)((iVar4 - iVar2 & 1U) != 0);
    }
    iVar2 = iVar3 - iVar1 >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((iVar3 - iVar1 & 1U) != 0);
    }
    OffsetRect(param_2,iVar2,dy);
  }
  return;
}

