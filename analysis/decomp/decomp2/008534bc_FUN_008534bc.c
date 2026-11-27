// 008534bc FUN_008534bc size=149

void FUN_008534bc(int *param_1,int param_2,uint param_3)

{
  bool bVar1;
  HWND pHVar2;
  int *piVar3;
  undefined4 uVar4;
  DWORD extraout_ECX;
  undefined4 extraout_EDX;
  int iVar5;
  int iVar6;
  uint dwNewLong;
  uint local_10;
  
  local_10 = param_3;
  FUN_00851db4(param_1,param_2);
  bVar1 = FUN_00840b60((int)param_1);
  if (bVar1) {
    iVar6 = -0x14;
    pHVar2 = (HWND)FUN_00840888(param_1);
    local_10 = GetWindowLongA(pHVar2,iVar6);
    local_10 = local_10 & 0xffff8fff;
    FUN_0083d6ac(param_1,&local_10);
    iVar6 = -0x14;
    dwNewLong = local_10;
    pHVar2 = (HWND)FUN_00840888(param_1);
    SetWindowLongA(pHVar2,iVar6,dwNewLong);
  }
  iVar6 = FUN_008220b0((int)param_1);
  if (-1 < iVar6 + -1) {
    iVar5 = 0;
    do {
      piVar3 = (int *)FUN_00822084((int)param_1,iVar5);
      uVar4 = FUN_00803d10(piVar3,(int)PTR_PTR_00848928);
      if ((char)uVar4 != '\0') {
        piVar3 = (int *)FUN_00822084((int)param_1,iVar5);
        FUN_0084da3c(piVar3,extraout_EDX,extraout_ECX);
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  return;
}

