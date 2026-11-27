// 0085910c FUN_0085910c size=256

void FUN_0085910c(int param_1)

{
  int *piVar1;
  BOOL BVar2;
  HWND pHVar3;
  uint uVar4;
  int cx;
  int X;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int Y;
  int cy;
  UINT uFlags;
  
  BVar2 = IsIconic(*(HWND *)(param_1 + 0x30));
  if (BVar2 == 0) {
    return;
  }
  SetActiveWindow(*(HWND *)(param_1 + 0x30));
  if ((*(int *)(param_1 + 0x44) != 0) &&
     ((*(char *)(param_1 + 0x5b) != '\0' || (*(char *)(*(int *)(param_1 + 0x44) + 0x57) != '\0'))))
  {
    pHVar3 = (HWND)FUN_00840888(*(int **)(param_1 + 0x44));
    BVar2 = IsWindowEnabled(pHVar3);
    if (BVar2 != 0) {
      DefWindowProcA(*(HWND *)(param_1 + 0x30),0x112,0xf120,0);
      goto LAB_00859175;
    }
  }
  FUN_00858074(*(HWND *)(param_1 + 0x30),9);
LAB_00859175:
  uFlags = 0;
  cy = 1;
  uVar4 = (**(code **)PTR_DAT_008c3cd8)();
  cx = (int)uVar4 >> 1;
  if (cx < 0) {
    cx = cx + (uint)((uVar4 & 1) != 0);
  }
  Y = 0;
  uVar4 = (**(code **)PTR_DAT_008c3cd8)();
  X = (int)uVar4 >> 1;
  if (X < 0) {
    X = X + (uint)((uVar4 & 1) != 0);
  }
  SetWindowPos(*(HWND *)(param_1 + 0x30),(HWND)0x0,X,Y,cx,cy,uFlags);
  piVar1 = *(int **)(param_1 + 0x44);
  if (((piVar1 != (int *)0x0) && (*(char *)((int)piVar1 + 0x22b) == '\x01')) &&
     (*(char *)((int)piVar1 + 0x57) == '\0')) {
    FUN_00853d80(piVar1,0);
    FUN_0085619c(*(int **)(param_1 + 0x44),extraout_EDX,extraout_ECX);
  }
  FUN_00858754(param_1);
  if (*(int **)(DAT_008c5be0 + 100) != (int *)0x0) {
    pHVar3 = (HWND)FUN_00840888(*(int **)(DAT_008c5be0 + 100));
    SetFocus(pHVar3);
  }
  if (*(short *)(param_1 + 0x122) != 0) {
    (**(code **)(param_1 + 0x120))(*(undefined4 *)(param_1 + 0x124),param_1);
  }
  return;
}

