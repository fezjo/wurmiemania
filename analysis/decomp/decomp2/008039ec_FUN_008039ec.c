// 008039ec FUN_008039ec size=144

void FUN_008039ec(void)

{
  LSTATUS LVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined4 local_10;
  uint local_c;
  HKEY local_8;
  
  local_c = (uint)DAT_008c2024;
  LVar1 = RegOpenKeyExA((HKEY)&DAT_80000002,"SOFTWARE\\Borland\\Delphi\\RTL",0,1,&local_8);
  if (LVar1 == 0) {
    uVar2 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)register0x00000010 + -0x1c;
    local_10 = 4;
    RegQueryValueExA(local_8,"FPUMaskValue",(LPDWORD)0x0,(LPDWORD)0x0,(LPBYTE)&local_c,&local_10);
    *in_FS_OFFSET = uVar2;
    RegCloseKey(local_8);
    return;
  }
  DAT_008c2024 = DAT_008c2024 & 0xffc0 | (ushort)local_c & 0x3f;
  return;
}

