// 008125cc FUN_008125cc size=172

void FUN_008125cc(VARIANTARG *param_1)

{
  BSTR pOVar1;
  char cVar2;
  DWORD DVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *local_14;
  BSTR local_10;
  undefined1 local_c [8];
  
  puStack_1c = local_c + 8;
  local_14 = (undefined *)0x0;
  local_10 = (LPCWSTR)0x0;
  puStack_20 = &LAB_00812678;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_008135c0(&local_10,param_1);
  pOVar1 = local_10;
  DVar3 = (**(code **)PTR_DAT_008c4058)();
  if (DVar3 == 0x80020005) {
    FUN_00804bbc((int *)&local_14,local_10);
    cVar2 = FUN_0080a1e0(local_14,(float10 *)local_c);
    if (cVar2 == '\0') {
      FUN_0080f7dc(0x80020005,CONCAT22(extraout_var_01,(param_1->n1).n2.vt),
                   CONCAT22(extraout_var_00,6));
    }
  }
  else if (DVar3 != 0) {
    FUN_0080f7dc(DVar3,CONCAT22((short)(DVar3 >> 0x10),(param_1->n1).n2.vt),CONCAT22(extraout_var,6)
                );
  }
  *in_FS_OFFSET = pOVar1;
  FUN_00804934((int *)&local_14);
  FUN_00805040(&local_10);
  return;
}

