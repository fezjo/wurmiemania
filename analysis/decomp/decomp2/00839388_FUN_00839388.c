// 00839388 FUN_00839388 size=117

undefined4 FUN_00839388(int *param_1,undefined4 param_2,undefined4 param_3)

{
  HPALETTE pHVar1;
  HDC hdc;
  UINT UVar2;
  undefined4 uVar3;
  HWND pHStack_14;
  
  uVar3 = 0;
  if (*(char *)((int)param_1 + 0x57) != '\0') {
    pHVar1 = (HPALETTE)FUN_00803d80(param_1,param_2,param_3);
    if (pHVar1 != (HPALETTE)0x0) {
      hdc = (HDC)(**(code **)(*param_1 + 0x48))(param_1,&pHStack_14);
      pHVar1 = SelectPalette(hdc,pHVar1,-(uint)((char)param_2 != '\x01'));
      UVar2 = RealizePalette(hdc);
      if (UVar2 != 0) {
        (**(code **)(*param_1 + 0x7c))();
      }
      SelectPalette(hdc,pHVar1,-1);
      ReleaseDC(pHStack_14,hdc);
      uVar3 = 1;
    }
  }
  return uVar3;
}

