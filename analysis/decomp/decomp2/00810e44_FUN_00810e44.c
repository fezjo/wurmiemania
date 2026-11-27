// 00810e44 FUN_00810e44 size=238

void FUN_00810e44(VARIANTARG *param_1)

{
  bool bVar1;
  int iVar2;
  DWORD DVar3;
  int extraout_ECX;
  uint extraout_ECX_00;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_20 [3];
  uint local_14;
  BSTR local_10;
  uint local_c;
  int local_8;
  
  puStack_28 = (undefined1 *)(local_20 + 7);
  local_20[0] = 0;
  local_10 = (LPCWSTR)0x0;
  puStack_2c = &LAB_00810f32;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  FUN_008135c0(&local_10,param_1);
  FUN_00804bbc(local_20,local_10);
  bVar1 = FUN_00808db8(local_20[0],&local_c,extraout_ECX);
  if (!bVar1) {
    iVar2 = (**(code **)PTR_DAT_008c40a0)();
    if (iVar2 == 0) {
      local_8 = (int)local_14 >> 0x1f;
      local_c = local_14;
    }
    else {
      DVar3 = (**(code **)PTR_DAT_008c3e48)();
      if (DVar3 == 0) {
        local_c = FUN_00802b54();
        local_8 = extraout_EDX_00;
      }
      else if (DVar3 == 0x80020005) {
        local_c = FUN_008115f8(param_1,extraout_EDX,extraout_ECX_00);
        local_c = local_c & 0x7f;
        local_8 = 0;
      }
      else {
        FUN_0080f7dc(DVar3,CONCAT22((short)((uint)extraout_EDX >> 0x10),(param_1->n1).n2.vt),
                     CONCAT22((short)(extraout_ECX_00 >> 0x10),0x14));
        local_c = 0;
        local_8 = 0;
      }
    }
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00810f39;
  puStack_2c = (undefined1 *)0x810f29;
  FUN_00804934(local_20);
  puStack_2c = (undefined1 *)0x810f31;
  FUN_00805040(&local_10);
  return;
}

