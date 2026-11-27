// 00847100 FUN_00847100 size=127

void FUN_00847100(int *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  HIMAGELIST himl;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_0084717f;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar2 = FUN_008470dc(param_1);
  if (iVar2 <= param_2) {
    FUN_00806798((undefined4 *)PTR_PTR_008c3c88,&local_8);
    piVar3 = FUN_0080c3ac((int *)PTR_DAT_00816994,'\x01',local_8);
    FUN_00804350((int)piVar3);
  }
  bVar1 = FUN_00846d98((int)param_1);
  uVar4 = extraout_ECX;
  uVar5 = extraout_EDX;
  if (bVar1) {
    himl = (HIMAGELIST)FUN_00846ed4(param_1);
    ImageList_Remove(himl,param_2);
    uVar4 = extraout_ECX_00;
    uVar5 = extraout_EDX_00;
  }
  FUN_00803d80(param_1,uVar5,uVar4);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00847186;
  puStack_18 = (undefined1 *)0x84717e;
  FUN_00804934(&local_8);
  return;
}

