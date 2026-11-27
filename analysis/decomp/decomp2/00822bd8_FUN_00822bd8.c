// 00822bd8 FUN_00822bd8 size=173

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

HWND FUN_00822bd8(void)

{
  BOOL BVar1;
  HWND hWnd;
  undefined1 *dwNewLong;
  undefined4 in_stack_00000004;
  tagWNDCLASSA local_2c;
  
  _DAT_008c24d8 = DAT_008c5664;
  BVar1 = GetClassInfoA(DAT_008c5664,PTR_s_TPUtilWindow_008c24ec,&local_2c);
  if ((BVar1 == 0) || (local_2c.lpfnWndProc != DefWindowProcA)) {
    if (BVar1 != 0) {
      UnregisterClassA(PTR_s_TPUtilWindow_008c24ec,DAT_008c5664);
    }
    RegisterClassA((WNDCLASSA *)&DAT_008c24c8);
  }
  hWnd = FUN_008076a4(0x80,PTR_s_TPUtilWindow_008c24ec,"",(LPVOID)0x0,DAT_008c5664,(HMENU)0x0,
                      (HWND)0x0,0,0,0,0,0x80000000);
  if (in_stack_00000004._2_2_ != 0) {
    dwNewLong = FUN_00822b1c();
    SetWindowLongA(hWnd,-4,(LONG)dwNewLong);
  }
  return hWnd;
}

