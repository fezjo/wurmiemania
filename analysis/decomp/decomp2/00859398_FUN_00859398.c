// 00859398 FUN_00859398 size=184

undefined4 FUN_00859398(int param_1,int *param_2)

{
  int *piVar1;
  HWND pHVar2;
  HANDLE pvVar3;
  LRESULT LVar4;
  LONG LVar5;
  DWORD extraout_ECX;
  DWORD extraout_ECX_00;
  DWORD DVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar7;
  undefined4 uVar8;
  
  uVar8 = 0;
  if ((0xff < (uint)param_2[1]) && ((uint)param_2[1] < 0x109)) {
    pHVar2 = GetCapture();
    if (pHVar2 == (HWND)0x0) {
      pHVar2 = (HWND)*param_2;
      piVar1 = *(int **)(param_1 + 0x44);
      DVar6 = extraout_ECX;
      uVar7 = extraout_EDX;
      if ((piVar1 == (int *)0x0) || (pHVar2 != (HWND)piVar1[0x95])) {
        while( true ) {
          pvVar3 = FUN_00836f9c(pHVar2,uVar7,DVar6);
          if ((pvVar3 != (HANDLE)0x0) || (pHVar2 == (HWND)0x0)) break;
          pHVar2 = GetParent(pHVar2);
          DVar6 = extraout_ECX_00;
          uVar7 = extraout_EDX_00;
        }
        if (pHVar2 == (HWND)0x0) {
          pHVar2 = (HWND)*param_2;
        }
      }
      else {
        pHVar2 = (HWND)FUN_00840888(piVar1);
      }
      LVar4 = SendMessageA(pHVar2,param_2[1] + 0xbc00,param_2[2],param_2[3]);
      if (LVar4 != 0) {
        uVar8 = 1;
      }
    }
    else {
      LVar5 = GetWindowLongA(pHVar2,-6);
      if (LVar5 == DAT_008c5664) {
        LVar4 = SendMessageA(pHVar2,param_2[1] + 0xbc00,param_2[2],param_2[3]);
        if (LVar4 != 0) {
          uVar8 = 1;
        }
      }
    }
  }
  return uVar8;
}

