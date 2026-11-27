// 008065f8 FUN_008065f8 size=159

void FUN_008065f8(int *param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_00806697;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00804934(param_2);
  bVar5 = true;
  FUN_008051b8(param_1,(int *)0x0);
  if (!bVar5) {
    uVar1 = FUN_008051ac((int)param_1);
    FUN_00804f80(&local_8,uVar1 * 3);
    uVar1 = FUN_008051ac((int)param_1);
    iVar2 = FUN_00804bf4((int)local_8);
    puVar3 = FUN_0080519c((undefined *)param_1);
    puVar4 = FUN_00804df4((undefined *)local_8);
    iVar2 = FUN_008063e4((int)puVar4,iVar2 + 1,(int)puVar3,uVar1);
    if (iVar2 < 1) {
      FUN_00804934(&local_8);
    }
    else {
      FUN_00804f80(&local_8,iVar2 - 1);
    }
    FUN_00804988(param_2,local_8);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0080669e;
  puStack_18 = (undefined1 *)0x806696;
  FUN_00804934(&local_8);
  return;
}

