// 0082913c FUN_0082913c size=228

void FUN_0082913c(int *param_1)

{
  HDC hdc;
  HGDIOBJ pvVar1;
  HPALETTE pHVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  if (param_1[0x16] == 0) {
    return;
  }
  puStack_14 = (undefined1 *)0x82915a;
  FUN_00825a2c((int)param_1);
  puStack_18 = &LAB_0082921b;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0082a544((int *)param_1[0x16],extraout_EDX,extraout_ECX);
  FUN_00828fb8(*(int *)(*(int *)(param_1[0x16] + 0x28) + 8));
  FUN_0082a644(param_1[0x16]);
  hdc = CreateCompatibleDC((HDC)0x0);
  pvVar1 = *(HGDIOBJ *)(*(int *)(param_1[0x16] + 0x28) + 8);
  if (pvVar1 == (HGDIOBJ)0x0) {
    param_1[0x17] = 0;
  }
  else {
    pvVar1 = SelectObject(hdc,pvVar1);
    param_1[0x17] = (int)pvVar1;
  }
  pHVar2 = *(HPALETTE *)(*(int *)(param_1[0x16] + 0x28) + 0x10);
  if (pHVar2 == (HPALETTE)0x0) {
    param_1[0x18] = 0;
  }
  else {
    pHVar2 = SelectPalette(hdc,pHVar2,-1);
    param_1[0x18] = (int)pHVar2;
    RealizePalette(hdc);
  }
  FUN_00825d68(param_1,(int)hdc);
  FUN_0081969c(DAT_008c27a8,(int)param_1);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = (undefined1 *)0x829222;
  puStack_18 = (undefined1 *)0x82921a;
  FUN_00825be0((int)param_1);
  return;
}

