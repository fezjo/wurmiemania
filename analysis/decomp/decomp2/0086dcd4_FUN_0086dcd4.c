// 0086dcd4 FUN_0086dcd4 size=96

void FUN_0086dcd4(int param_1,undefined1 param_2)

{
  bool bVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_0086dd34;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  bVar1 = FUN_0086dd40(param_1);
  if (bVar1) {
    FUN_00806798(&PTR_DAT_0086d7d8,&local_8);
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_8);
    FUN_00804350((int)piVar2);
  }
  else {
    *(undefined1 *)(param_1 + 0x1c) = param_2;
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0086dd3b;
  puStack_18 = (undefined1 *)0x86dd33;
  FUN_00804934(&local_8);
  return;
}

