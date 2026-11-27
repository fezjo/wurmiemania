// 0086df14 FUN_0086df14 size=138

void FUN_0086df14(int *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_0086df9e;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  cVar1 = (**(code **)(*param_1 + 0xc))();
  if (cVar1 == '\0') {
    FUN_00806798(&PTR_DAT_0086d7f0,&local_8);
    piVar3 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_8);
    FUN_00804350((int)piVar3);
  }
  else {
    iVar2 = FUN_00819390(param_1[0xc],param_2);
    if (iVar2 < 0) {
      FUN_00803d80(param_1,param_2,extraout_ECX);
      FUN_00819188((int *)param_1[0xc],param_2);
      FUN_0086de98((int)param_1);
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0086dfa5;
  puStack_1c = (undefined1 *)0x86df9d;
  FUN_00804934(&local_8);
  return;
}

