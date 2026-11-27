// 0086e210 FUN_0086e210 size=195

void FUN_0086e210(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  local_c = (undefined4 *)0x0;
  puStack_18 = &LAB_0086e2d3;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_1 != DAT_008c86c8) {
    FUN_00804914("Assertion failure");
    puVar1 = puStack_14;
  }
  puStack_14 = puVar1;
  param_1[0xb] = param_1[0xb] + -1;
  if (param_1[0xb] == 0) {
    cVar2 = (**(code **)(*param_1 + 0xc))();
    if (cVar2 == '\0') {
      FUN_00806798(&PTR_DAT_0086d7f0,&local_8);
      piVar3 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_8);
      FUN_00804350((int)piVar3);
    }
    if (DAT_008c3544 == '\0') {
      (**(code **)(*param_1 + 4))();
    }
    DAT_008c86c8 = (int *)0x0;
  }
  else if (param_1[0xb] < 0) {
    FUN_00806798(&PTR_DAT_0086d7f8,(int *)&local_c);
    piVar3 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_c);
    FUN_00804350((int)piVar3);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0086e2da;
  puStack_18 = (undefined1 *)0x86e2d2;
  FUN_00804958((int *)&local_c,2);
  return;
}

