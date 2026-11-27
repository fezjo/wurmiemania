// 00884150 FUN_00884150 size=193

void FUN_00884150(HWND param_1)

{
  HWND pHVar1;
  int iVar2;
  BOOL BVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  BVar3 = IsWindow(param_1);
  if ((BVar3 != 0) && (DAT_008c8750 != 0)) {
    iVar6 = 0;
    if (-1 < DAT_008c8750 + -1) {
      iVar4 = 0;
      iVar5 = DAT_008c8750;
      do {
        pHVar1 = *(HWND *)(DAT_008c8754 + iVar4 * 4);
        if (param_1 != pHVar1) {
          *(HWND *)(DAT_008c8754 + iVar6 * 4) = pHVar1;
          iVar2 = DAT_008c8758;
          *(undefined4 *)(DAT_008c8758 + iVar6 * 8) = *(undefined4 *)(DAT_008c8758 + iVar4 * 8);
          *(undefined4 *)(iVar2 + 4 + iVar6 * 8) = *(undefined4 *)(iVar2 + 4 + iVar4 * 8);
          iVar6 = iVar6 + 1;
        }
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    DAT_008c8750 = DAT_008c8750 + -1;
    FUN_00805c1c(&DAT_008c8754,(int)PTR_DAT_00883fd8,1,DAT_008c8750);
    FUN_00805c1c(&DAT_008c8758,(int)PTR_DAT_00884000,1,DAT_008c8750);
    if (DAT_008c8750 == 0) {
      UnhookWindowsHookEx(DAT_008c875c);
    }
  }
  return;
}

