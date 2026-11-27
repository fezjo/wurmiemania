// 00811440 FUN_00811440 size=183

void FUN_00811440(VARIANTARG *param_1)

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
  short local_e;
  BSTR local_c;
  char local_5;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = (undefined *)0x0;
  local_c = (LPCWSTR)0x0;
  puStack_20 = &LAB_008114f7;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_008135c0(&local_c,param_1);
  pOVar1 = local_c;
  DVar3 = (**(code **)PTR_DAT_008c3de4)();
  if (DVar3 == 0x80020005) {
    FUN_00804bbc((int *)&local_14,local_c);
    cVar2 = FUN_00808ea4(local_14,&local_5);
    if (cVar2 == '\0') {
      FUN_0080f7dc(0x80020005,CONCAT22(extraout_var_01,(param_1->n1).n2.vt),
                   CONCAT22(extraout_var_00,0xb));
    }
  }
  else if (DVar3 == 0) {
    local_5 = '\x01' - (local_e == 0);
  }
  else {
    FUN_0080f7dc(DVar3,CONCAT22((short)(DVar3 >> 0x10),(param_1->n1).n2.vt),
                 CONCAT22(extraout_var,0xb));
  }
  *in_FS_OFFSET = pOVar1;
  FUN_00804934((int *)&local_14);
  FUN_00805040(&local_c);
  return;
}

