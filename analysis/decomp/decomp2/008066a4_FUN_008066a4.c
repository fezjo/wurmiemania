// 008066a4 FUN_008066a4 size=151

void FUN_008066a4(undefined *param_1,BSTR *param_2)

{
  UINT UVar1;
  uint uVar2;
  uint uVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (OLECHAR *)0x0;
  puStack_18 = &LAB_0080673b;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00805040(param_2);
  if (param_1 != (undefined *)0x0) {
    UVar1 = FUN_00804bf4((int)param_1);
    FUN_00805288(&local_8,UVar1);
    uVar2 = FUN_00804bf4((int)param_1);
    uVar3 = FUN_008051ac((int)local_8);
    puVar4 = FUN_00804df4(param_1);
    puVar5 = FUN_0080519c((undefined *)local_8);
    iVar6 = FUN_008064c0((int)puVar5,uVar3 + 1,(int)puVar4,uVar2);
    if (iVar6 < 1) {
      FUN_00805040(&local_8);
    }
    else {
      FUN_00805288(&local_8,iVar6 - 1);
    }
    FUN_0080507c(param_2,local_8);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00806742;
  puStack_18 = (undefined1 *)0x80673a;
  FUN_00805040(&local_8);
  return;
}

