// 0086dd74 FUN_0086dd74 size=128

void FUN_0086dd74(int *param_1,undefined4 param_2)

{
  char cVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_0086ddf4;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  cVar1 = (**(code **)(*param_1 + 0xc))();
  uVar3 = extraout_ECX;
  if (cVar1 != '\0') {
    FUN_00806798(&PTR_DAT_0086d7e8,&local_8);
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_8);
    FUN_00804350((int)piVar2);
    uVar3 = extraout_ECX_00;
  }
  *(undefined1 *)(param_1 + 0xe) = 0;
  FUN_00803d80(param_1,param_2,uVar3);
  FUN_00819188((int *)param_1[0xc],(int)param_1);
  FUN_0086e890(param_1[10]);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0086ddfb;
  puStack_18 = (undefined1 *)0x86ddf3;
  FUN_00804934(&local_8);
  return;
}

