// 008505d4 FUN_008505d4 size=77

undefined4 FUN_008505d4(void)

{
  BOOL BVar1;
  undefined4 *puVar2;
  HWND in_stack_00000004;
  
  if (in_stack_00000004 != DAT_008c2d60) {
    BVar1 = IsWindowVisible(in_stack_00000004);
    if (BVar1 != 0) {
      BVar1 = IsWindowEnabled(in_stack_00000004);
      if (BVar1 != 0) {
        puVar2 = (undefined4 *)FUN_0080273c(8);
        *puVar2 = DAT_008c2d6c;
        puVar2[1] = in_stack_00000004;
        DAT_008c2d6c = puVar2;
        EnableWindow(in_stack_00000004,0);
      }
    }
  }
  return 0xffffffff;
}

