// 008840bc FUN_008840bc size=147

void FUN_008840bc(HWND param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  int iVar2;
  BOOL BVar3;
  DWORD dwThreadId;
  
  BVar3 = IsWindow(param_1);
  if (BVar3 != 0) {
    if (DAT_008c8750 == 0) {
      dwThreadId = GetCurrentThreadId();
      DAT_008c875c = SetWindowsHookExA(4,FUN_00884028,(HINSTANCE)0x0,dwThreadId);
    }
    DAT_008c8750 = DAT_008c8750 + 1;
    FUN_00805c1c(&DAT_008c8754,(int)PTR_DAT_00883fd8,1,DAT_008c8750);
    *(HWND *)(DAT_008c8754 + -4 + DAT_008c8750 * 4) = param_1;
    FUN_00805c1c(&DAT_008c8758,(int)PTR_DAT_00884000,1,DAT_008c8750);
    iVar2 = DAT_008c8758;
    iVar1 = DAT_008c8750;
    *(undefined4 *)(DAT_008c8758 + -8 + DAT_008c8750 * 8) = param_4;
    *(undefined4 *)(iVar2 + -4 + iVar1 * 8) = param_5;
  }
  return;
}

