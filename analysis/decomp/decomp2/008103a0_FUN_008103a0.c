// 008103a0 FUN_008103a0 size=163

void FUN_008103a0(VARIANTARG *param_1)

{
  BSTR pOVar1;
  bool bVar2;
  DWORD DVar3;
  undefined2 extraout_var;
  int extraout_ECX;
  uint extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  byte *local_10;
  BSTR local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = (LPCWSTR)0x0;
  local_10 = (byte *)0x0;
  puStack_1c = &LAB_00810443;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_008135c0(&local_c,param_1);
  pOVar1 = local_c;
  DVar3 = (**(code **)PTR_DAT_008c40a0)();
  if (DVar3 == 0x80020005) {
    FUN_00804bbc((int *)&local_10,local_c);
    bVar2 = FUN_00808d98(local_10,&local_8,extraout_ECX);
    if (!bVar2) {
      local_8 = FUN_008115f8(param_1,extraout_EDX,extraout_ECX_00);
      local_8 = local_8 & 0x7f;
    }
  }
  else if (DVar3 != 0) {
    FUN_0080f7dc(DVar3,CONCAT22((short)(DVar3 >> 0x10),(param_1->n1).n2.vt),CONCAT22(extraout_var,3)
                );
  }
  *in_FS_OFFSET = pOVar1;
  FUN_00804934((int *)&local_10);
  FUN_00805040(&local_c);
  return;
}

