// 00838c64 FUN_00838c64 size=50

void FUN_00838c64(int *param_1)

{
  if (param_1[0x17] != 0) {
    FUN_00825d68(param_1,0);
    FUN_00819738(DAT_008c5b8c,(int)param_1);
    ReleaseDC((HWND)param_1[0x18],(HDC)param_1[0x17]);
    param_1[0x17] = 0;
  }
  return;
}

