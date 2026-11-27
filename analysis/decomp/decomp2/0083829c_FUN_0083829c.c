// 0083829c FUN_0083829c size=368

void FUN_0083829c(int *param_1,char param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  HWND pHVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar4;
  
  DAT_008c5b5c = param_1;
  param_1[1] = 0;
  GetCursorPos((LPPOINT)&DAT_008c5b68);
  piVar1 = DAT_008c5b5c;
  DAT_008c5b5c[3] = DAT_008c5b68;
  piVar1[4] = DAT_008c5b6c;
  DAT_008c5b70 = GetCursor();
  DAT_008c5b64 = FUN_008374c8();
  DAT_008c5b74 = param_3;
  uVar2 = FUN_00803d10(param_1,(int)PTR_PTR_00835224);
  if ((char)uVar2 == '\0') {
    if (param_2 == '\0') {
      DAT_008c5b78 = '\0';
    }
    else {
      DAT_008c5b78 = '\x01';
    }
  }
  else {
    iVar4 = param_1[0x11];
    if (param_1[0x13] - iVar4 < 1) {
      param_1[8] = 0;
      param_1[9] = 0;
    }
    else {
      *(double *)(param_1 + 8) =
           (double)(param_1[3] - iVar4) / (double)(param_1[0x13] - param_1[0x11]);
    }
    if (param_1[0x14] - param_1[0x12] < 1) {
      param_1[10] = 0;
      param_1[0xb] = 0;
    }
    else {
      *(double *)(param_1 + 10) =
           (double)(param_1[4] - param_1[0x12]) / (double)(param_1[0x14] - param_1[0x12]);
    }
    if (param_2 == '\0') {
      DAT_008c5b78 = '\0';
    }
    else {
      DAT_008c5b78 = '\x02';
      (**(code **)(*param_1 + 0x30))();
    }
  }
  DAT_008c5b7c = (int *)(**(code **)(*DAT_008c5b5c + 8))();
  uVar2 = extraout_ECX;
  if (DAT_008c5b7c != (int *)0x0) {
    iVar4 = DAT_008c5b6c;
    pHVar3 = GetDesktopWindow();
    FUN_00842244(DAT_008c5b7c,pHVar3,DAT_008c5b68,iVar4);
    uVar2 = extraout_ECX_00;
  }
  DAT_008c5b84 = FUN_00803b54((int *)PTR_PTR_008372d0,'\x01',uVar2);
  if (DAT_008c5b78 != '\0') {
    FUN_00837fcc((POINT *)&DAT_008c5b68);
  }
  return;
}

