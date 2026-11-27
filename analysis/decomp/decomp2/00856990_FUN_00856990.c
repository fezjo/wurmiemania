// 00856990 FUN_00856990 size=215

void FUN_00856990(int *param_1)

{
  bool bVar1;
  HWND pHVar2;
  uint uVar3;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  int iVar4;
  UINT flags;
  
  if (((*(byte *)(param_1 + 7) & 0x10) == 0) && (DAT_008c2d54 != (code *)0x0)) {
    bVar1 = FUN_00840b60((int)param_1);
    if (bVar1) {
      iVar4 = -0x14;
      pHVar2 = (HWND)FUN_00840888(param_1);
      uVar3 = GetWindowLongA(pHVar2,iVar4);
      if (((char)param_1[0xb8] == '\0') && ((char)param_1[0xba] == '\0')) {
        uVar3 = uVar3 & 0xfff7ffff;
        iVar4 = -0x14;
        pHVar2 = (HWND)FUN_00840888(param_1);
        SetWindowLongA(pHVar2,iVar4,uVar3);
        flags = 0x485;
        hrgnUpdate = (HRGN)0x0;
        lprcUpdate = (RECT *)0x0;
        pHVar2 = (HWND)FUN_00840888(param_1);
        RedrawWindow(pHVar2,lprcUpdate,hrgnUpdate,flags);
      }
      else {
        if ((uVar3 & 0x80000) == 0) {
          uVar3 = uVar3 | 0x80000;
          iVar4 = -0x14;
          pHVar2 = (HWND)FUN_00840888(param_1);
          SetWindowLongA(pHVar2,iVar4,uVar3);
        }
        FUN_00840888(param_1);
        (*DAT_008c2d54)();
      }
    }
  }
  return;
}

