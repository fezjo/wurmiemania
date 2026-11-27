// 00830f30 FUN_00830f30 size=127

void FUN_00830f30(int param_1)

{
  UINT_PTR UVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_00830faf;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  KillTimer(*(HWND *)(param_1 + 0x34),1);
  if (((*(UINT *)(param_1 + 0x30) != 0) && (*(char *)(param_1 + 0x40) != '\0')) &&
     (*(short *)(param_1 + 0x3a) != 0)) {
    UVar1 = SetTimer(*(HWND *)(param_1 + 0x34),1,*(UINT *)(param_1 + 0x30),(TIMERPROC)0x0);
    if (UVar1 == 0) {
      FUN_00806798((undefined4 *)PTR_PTR_008c40c8,&local_8);
      piVar2 = FUN_0080c3ac((int *)PTR_DAT_00816938,'\x01',local_8);
      FUN_00804350((int)piVar2);
    }
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00830fb6;
  puStack_18 = (undefined1 *)0x830fae;
  FUN_00804934(&local_8);
  return;
}

