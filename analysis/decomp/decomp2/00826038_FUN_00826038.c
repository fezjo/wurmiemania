// 00826038 FUN_00826038 size=156

void FUN_00826038(void)

{
  DWORD DVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_118;
  undefined1 *puStack_114;
  undefined1 *puStack_110;
  undefined4 *local_108;
  CHAR local_104 [256];
  
  puStack_110 = local_104 + 0x100;
  local_108 = (undefined4 *)0x0;
  puStack_114 = &LAB_008260d4;
  uStack_118 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_118;
  DVar1 = GetLastError();
  if (DVar1 != 0) {
    DVar1 = FormatMessageA(0x1000,(LPCVOID)0x0,DVar1,0x400,local_104,0x100,(va_list *)0x0);
    if (DVar1 != 0) {
      FUN_00804ba4((int *)&local_108,local_104,0x100);
      piVar2 = FUN_0080c3ac((int *)PTR_DAT_00816938,'\x01',local_108);
      FUN_00804350((int)piVar2);
      goto LAB_008260bb;
    }
  }
  FUN_00825fe4();
LAB_008260bb:
  *in_FS_OFFSET = uStack_118;
  puStack_110 = &LAB_008260db;
  puStack_114 = (undefined1 *)0x8260d3;
  FUN_00804934((int *)&local_108);
  return;
}

