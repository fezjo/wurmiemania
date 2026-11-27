// 0083dd28 FUN_0083dd28 size=150

void FUN_0083dd28(int *param_1)

{
  HWND hWndInsertAfter;
  int iVar1;
  int iVar2;
  int iVar3;
  int cy;
  UINT uFlags;
  
  if (param_1[0x60] == 0) {
    (**(code **)(*param_1 + 0xa0))();
    SetPropA((HWND)param_1[0x60],(LPCSTR)(uint)DAT_008c5b4a,param_1);
    SetPropA((HWND)param_1[0x60],(LPCSTR)(uint)DAT_008c5b48,param_1);
    if (param_1[0xc] != 0) {
      uFlags = 0x13;
      cy = 0;
      iVar3 = 0;
      iVar2 = 0;
      iVar1 = 0;
      hWndInsertAfter = (HWND)FUN_0083dce0(param_1[0xc],(int)param_1);
      SetWindowPos((HWND)param_1[0x60],hWndInsertAfter,iVar1,iVar2,iVar3,cy,uFlags);
    }
    iVar1 = FUN_0083d5b8((int)param_1);
    if (-1 < iVar1 + -1) {
      iVar2 = 0;
      do {
        iVar3 = FUN_0083d57c((int)param_1,iVar2);
        FUN_00839710(iVar3);
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return;
}

