// 0086e720 FUN_0086e720 size=141

void FUN_0086e720(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  puStack_1c = &LAB_0086e7ca;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_24 = (undefined1 *)0x86e74b;
  local_8 = param_1;
  piVar1 = (int *)FUN_00819724(*(int *)(param_1 + 4));
  puStack_28 = &LAB_0086e7ad;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00819390((int)piVar1,param_2);
  if (iVar2 < 0) {
    FUN_00819188(piVar1,param_2);
  }
  else {
    FUN_00806798(&PTR_DAT_0086d7e0,(int *)&local_c);
    piVar1 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_c);
    FUN_00804350((int)piVar1);
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0086e7b4;
  puStack_28 = (undefined1 *)0x86e7ac;
  FUN_00819788(*(int *)(local_8 + 4));
  return;
}

