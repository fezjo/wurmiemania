// 0085a120 FUN_0085a120 size=133

void FUN_0085a120(int param_1)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  HWND hWndParent;
  BOOL BVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar6;
  int iVar7;
  HWND hWnd;
  undefined1 local_8 [4];
  
  if (*(int *)(param_1 + 0x30) != 0) {
    iVar2 = FUN_0085727c(DAT_008c5be0);
    uVar5 = extraout_ECX;
    uVar6 = extraout_EDX;
    if (-1 < iVar2 + -1) {
      iVar7 = 0;
      do {
        piVar3 = (int *)FUN_00857268(DAT_008c5be0,iVar7);
        uVar5 = extraout_ECX_00;
        uVar6 = extraout_EDX_00;
        if (*(char *)((int)piVar3 + 0x57) != '\0') {
          if ((piVar3[100] == 0) ||
             (bVar1 = FUN_00840b60((int)piVar3), uVar5 = extraout_ECX_01, uVar6 = extraout_EDX_01,
             bVar1)) {
LAB_0085a187:
            FUN_0085a0c4(1,uVar6,uVar5,(int)(local_8 + 4));
            return;
          }
          hWnd = (HWND)piVar3[100];
          hWndParent = (HWND)FUN_00840888(piVar3);
          BVar4 = IsChild(hWndParent,hWnd);
          uVar5 = extraout_ECX_02;
          uVar6 = extraout_EDX_02;
          if (BVar4 == 0) goto LAB_0085a187;
        }
        iVar7 = iVar7 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_0085a0c4(0,uVar6,uVar5,(int)(local_8 + 4));
  }
  return;
}

