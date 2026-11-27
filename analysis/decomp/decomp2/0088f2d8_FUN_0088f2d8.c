// 0088f2d8 FUN_0088f2d8 size=188

void FUN_0088f2d8(byte param_1,uint param_2)

{
  uint uVar1;
  LONG LVar2;
  DEVMODEA local_a8;
  
  FUN_0088f090();
  FUN_0080315c((undefined4 *)&local_a8,0x9c,0);
  local_a8.dmSize = 0x9c;
  uVar1 = (uint)param_1;
  local_a8.dmBitsPerPel = (DWORD)*(byte *)(DAT_008c877c + 4 + uVar1 * 10);
  local_a8.dmPelsWidth = (DWORD)*(ushort *)(DAT_008c877c + uVar1 * 10);
  local_a8.dmPelsHeight = (DWORD)*(ushort *)(DAT_008c877c + 2 + uVar1 * 10);
  local_a8.dmFields = 0x1c0000;
  if (0 < (int)param_2) {
    local_a8.dmFields = 0x5c0000;
    if ((int)(uint)*(byte *)(DAT_008c877c + 5 + uVar1 * 10) < (int)param_2) {
      param_2 = (uint)*(byte *)(DAT_008c877c + 5 + (uint)param_1 * 10);
    }
    local_a8.dmDisplayFrequency = param_2;
  }
  LVar2 = ChangeDisplaySettingsA(&local_a8,4);
  if (LVar2 == 0) {
    DAT_008c3aa0 = uVar1;
  }
  return;
}

