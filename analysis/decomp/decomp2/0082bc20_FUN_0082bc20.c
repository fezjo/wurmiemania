// 0082bc20 FUN_0082bc20 size=53

void FUN_0082bc20(void)

{
  HDC hdc;
  
  hdc = GetDC((HWND)0x0);
  DAT_008c5894 = GetDeviceCaps(hdc,0x5a);
  ReleaseDC((HWND)0x0,hdc);
  DAT_008c588c = FUN_00826620((undefined4 *)&DAT_008c27bc);
  return;
}

