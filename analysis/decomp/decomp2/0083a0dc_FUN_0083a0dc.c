// 0083a0dc FUN_0083a0dc size=85

void FUN_0083a0dc(int param_1,uint *param_2)

{
  undefined *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (uint *)0x0;
  uVar2 = 1;
  puStack_18 = &LAB_0083a131;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0083a0ac(param_1,&local_8);
  FUN_00804d40(local_8,param_2);
  if (!(bool)uVar2) {
    puVar1 = FUN_00804df4((undefined *)param_2);
    FUN_0083a088(param_1,puVar1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0083a138;
  puStack_18 = (undefined1 *)0x83a130;
  FUN_00804934(&local_8);
  return;
}

