// 00850710 FUN_00850710 size=97

undefined4 FUN_00850710(void)

{
  BOOL BVar1;
  uint uVar2;
  HWND in_stack_00000004;
  
  if ((in_stack_00000004 != DAT_008c2d60) && (in_stack_00000004 != *(HWND *)(DAT_008c5bdc + 0x30)))
  {
    BVar1 = IsWindowVisible(in_stack_00000004);
    if (BVar1 != 0) {
      BVar1 = IsWindowEnabled(in_stack_00000004);
      if (BVar1 != 0) {
        uVar2 = GetWindowLongA(in_stack_00000004,-0x14);
        if ((uVar2 & 8) == 0) {
          if (DAT_008c2d64 == (HWND)0x0) {
            DAT_008c2d64 = in_stack_00000004;
          }
        }
        else if (DAT_008c2d68 == (HWND)0x0) {
          DAT_008c2d68 = in_stack_00000004;
        }
      }
    }
  }
  return 0xffffffff;
}

