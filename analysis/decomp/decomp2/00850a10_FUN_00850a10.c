// 00850a10 FUN_00850a10 size=113

void FUN_00850a10(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd4;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  byte *local_10;
  int local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_1c = auStack_7 + 3;
  local_10 = (byte *)0x0;
  puStack_20 = &LAB_00850a81;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_24;
  piVar1 = FUN_008509e8(param_1);
  if (piVar1 == (int *)0x0) {
    local_c = param_1[2];
    local_8 = 0xb;
    piVar1 = &local_c;
    in_stack_ffffffd4 = 0;
    FUN_00806798((undefined4 *)PTR_PTR_008c3f14,(int *)&local_10);
    iVar2 = FUN_0080c3e8((int)PTR_DAT_00816994,'\x01',local_10,in_stack_ffffffd4,piVar1);
    FUN_00804350(iVar2);
  }
  *in_FS_OFFSET = in_stack_ffffffd4;
  puStack_24 = &LAB_00850a88;
  FUN_00804934((int *)&local_10);
  return;
}

