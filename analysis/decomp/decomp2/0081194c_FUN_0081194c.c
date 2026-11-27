// 0081194c FUN_0081194c size=181

void FUN_0081194c(VARIANTARG *param_1)

{
  BSTR pOVar1;
  char cVar2;
  DWORD DVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined *local_20;
  float10 local_1c;
  BSTR local_10;
  undefined8 local_c;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (undefined *)0x0;
  local_10 = (LPCWSTR)0x0;
  puStack_2c = &LAB_00811a01;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  FUN_008135c0(&local_10,param_1);
  pOVar1 = local_10;
  DVar3 = (**(code **)PTR_DAT_008c3e48)();
  if (DVar3 == 0x80020005) {
    FUN_00804bbc((int *)&local_20,local_10);
    cVar2 = FUN_0080a16c(local_20,&local_1c);
    if (cVar2 == '\0') {
      FUN_0080f7dc(0x80020005,CONCAT22(extraout_var_01,(param_1->n1).n2.vt),
                   CONCAT22(extraout_var_00,5));
    }
    else {
      local_c = (double)local_1c;
    }
  }
  else if (DVar3 != 0) {
    FUN_0080f7dc(DVar3,CONCAT22((short)(DVar3 >> 0x10),(param_1->n1).n2.vt),CONCAT22(extraout_var,5)
                );
  }
  *in_FS_OFFSET = pOVar1;
  FUN_00804934((int *)&local_20);
  FUN_00805040(&local_10);
  return;
}

