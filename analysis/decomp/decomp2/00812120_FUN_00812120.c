// 00812120 FUN_00812120 size=96

void FUN_00812120(undefined2 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  DWORD DVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  _union_2683 local_1c;
  
  VariantInit((VARIANTARG *)&local_1c.n2);
  local_1c.n2.vt = 5;
  local_1c._8_4_ = param_4;
  local_1c._12_4_ = param_5;
  DVar1 = (**(code **)PTR_DAT_008c3f9c)();
  FUN_0080f7dc(DVar1,CONCAT22(extraout_var_00,*param_1),CONCAT22(extraout_var,7));
  return;
}

