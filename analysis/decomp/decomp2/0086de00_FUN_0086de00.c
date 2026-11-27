// 0086de00 FUN_0086de00 size=137

void FUN_0086de00(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_0086de89;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  cVar1 = (**(code **)(*param_1 + 0xc))();
  if (cVar1 != '\0') {
    FUN_00806798(&PTR_DAT_0086d7e8,&local_8);
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_8);
    FUN_00804350((int)piVar2);
  }
  *(undefined1 *)(param_1 + 0xe) = 0;
  FUN_00803d80(param_1,param_2,param_3);
  FUN_00819188((int *)param_1[0xc],(int)param_1);
  FUN_0086e890(param_1[10]);
  *in_FS_OFFSET = param_4;
  puStack_1c = &LAB_0086de90;
  uStack_20 = 0x86de88;
  FUN_00804934(&local_8);
  return;
}

