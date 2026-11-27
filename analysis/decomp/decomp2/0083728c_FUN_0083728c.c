// 0083728c FUN_0083728c size=66

void FUN_0083728c(int *param_1)

{
  undefined4 uVar1;
  HWND hWnd;
  int *piVar2;
  
  ReleaseCapture();
  DAT_008c2bcc = (int *)0x0;
  if (param_1 != (int *)0x0) {
    uVar1 = FUN_00803d10(param_1,(int)PTR_LAB_008364a4);
    piVar2 = param_1;
    if ((char)uVar1 == '\0') {
      if (param_1[0xc] == 0) {
        return;
      }
      piVar2 = (int *)param_1[0xc];
      DAT_008c2bcc = param_1;
    }
    hWnd = (HWND)FUN_00840888(piVar2);
    SetCapture(hWnd);
  }
  return;
}

