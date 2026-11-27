// 0086e0fc FUN_0086e0fc size=165

void FUN_0086e0fc(int *param_1)

{
  char cVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_0086e1b0;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (param_1[0xb] == 0) {
    puStack_24 = (undefined1 *)0x86e121;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    cVar1 = (**(code **)(*param_1 + 0xc))();
    if (cVar1 == '\0') {
      puStack_24 = (undefined1 *)0x86e132;
      FUN_00806798(&PTR_DAT_0086d7f0,&local_8);
      puStack_24 = (undefined1 *)0x86e141;
      piVar2 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_8);
      puStack_24 = (undefined1 *)0x86e146;
      FUN_00804350((int)piVar2);
    }
    puStack_28 = &LAB_0086e164;
    uStack_2c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2c;
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)*param_1)();
    *in_FS_OFFSET = uStack_2c;
    DAT_008c86c8 = param_1;
  }
  else if (param_1 != DAT_008c86c8) {
    puStack_24 = (undefined1 *)0x86e197;
    FUN_00804914("Assertion failure");
  }
  param_1[0xb] = param_1[0xb] + 1;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0086e1b7;
  puStack_1c = (undefined1 *)0x86e1af;
  FUN_00804934(&local_8);
  return;
}

