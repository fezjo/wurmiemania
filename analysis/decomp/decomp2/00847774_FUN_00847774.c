// 00847774 FUN_00847774 size=108

void FUN_00847774(int param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_008477e0;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if (param_2 != (int *)0x0) {
    iVar1 = (**(code **)(*param_2 + 0x20))();
    if (*(int *)(param_1 + 0x30) <= iVar1) {
      iVar1 = (**(code **)(*param_2 + 0x2c))();
      if (*(int *)(param_1 + 0x34) <= iVar1) goto LAB_008477ca;
    }
    FUN_00806798((undefined4 *)PTR_PTR_008c3c74,&local_8);
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_00816994,'\x01',local_8);
    FUN_00804350((int)piVar2);
  }
LAB_008477ca:
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_008477e7;
  puStack_18 = (undefined1 *)0x8477df;
  FUN_00804934(&local_8);
  return;
}

