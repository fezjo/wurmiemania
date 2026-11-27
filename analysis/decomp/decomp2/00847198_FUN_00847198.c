// 00847198 FUN_00847198 size=53

void FUN_00847198(int *param_1,uint param_2)

{
  bool bVar1;
  COLORREF clrBk;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar3;
  
  bVar1 = FUN_00846d98((int)param_1);
  if (bVar1) {
    clrBk = FUN_00846be8(param_2);
    ImageList_SetBkColor((HIMAGELIST)param_1[0xf],clrBk);
    uVar2 = extraout_ECX_00;
    uVar3 = extraout_EDX_00;
  }
  else {
    param_1[0x11] = param_2;
    uVar2 = extraout_ECX;
    uVar3 = extraout_EDX;
  }
  FUN_00803d80(param_1,uVar3,uVar2);
  return;
}

