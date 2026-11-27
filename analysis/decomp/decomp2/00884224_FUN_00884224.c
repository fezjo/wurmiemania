// 00884224 FUN_00884224 size=101

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00884224(void)

{
  BOOL BVar1;
  tagWNDCLASSA tStack_28;
  
  _DAT_008c3918 = DAT_008c5664;
  BVar1 = GetClassInfoA(DAT_008c5664,PTR_s_GLSUtilWindow_008c392c,&tStack_28);
  if (BVar1 == 0) {
    RegisterClassA((WNDCLASSA *)&DAT_008c3908);
  }
  FUN_008076a4(0x80,PTR_s_GLSUtilWindow_008c392c,"",(LPVOID)0x0,DAT_008c5664,(HMENU)0x0,(HWND)0x0,0,
               0,0,0,0x80000000);
  return;
}

