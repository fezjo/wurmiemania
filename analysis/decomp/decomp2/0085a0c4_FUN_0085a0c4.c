// 0085a0c4 FUN_0085a0c4 size=90

void FUN_0085a0c4(byte param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  BOOL BVar1;
  
  BVar1 = IsWindowVisible(*(HWND *)(*(int *)(param_4 + -4) + 0x30));
  if (((byte)(1U - (BVar1 == 0)) == DAT_008c2e64) && (param_1 != DAT_008c2e64)) {
    SetWindowPos(*(HWND *)(*(int *)(param_4 + -4) + 0x30),(HWND)0x0,0,0,0,0,
                 (uint)*(ushort *)(&DAT_008c2e68 + (uint)param_1 * 2));
    DAT_008c2e64 = param_1;
  }
  return;
}

