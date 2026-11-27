// 0086dc5c FUN_0086dc5c size=105

void FUN_0086dc5c(int param_1,undefined1 param_2)

{
  bool bVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 *local_c;
  undefined1 local_5;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  puStack_18 = &LAB_0086dcc5;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  local_5 = param_2;
  bVar1 = FUN_0086dd40(param_1);
  if (bVar1) {
    FUN_00806798(&PTR_DAT_0086d7d8,(int *)&local_c);
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_c);
    FUN_00804350((int)piVar2);
  }
  else {
    *(undefined1 *)(param_1 + 0x1d) = local_5;
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0086dccc;
  puStack_18 = (undefined1 *)0x86dcc4;
  FUN_00804934((int *)&local_c);
  return;
}

