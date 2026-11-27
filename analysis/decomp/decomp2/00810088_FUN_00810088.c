// 00810088 FUN_00810088 size=125

void FUN_00810088(VARIANTARG *param_1,ushort *param_2,uint param_3)

{
  DWORD DVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  
  if ((*param_2 & 0xfff) < 0x14) {
    if (((ushort)param_3 & 0xfff) < 0x14) {
      DVar1 = (**(code **)PTR_DAT_008c3f9c)();
      FUN_0080f7dc(DVar1,CONCAT22(extraout_var_00,*param_2),param_3);
    }
    else {
      FUN_0080f348(CONCAT22((short)((uint)param_1 >> 0x10),*param_2),param_3);
    }
  }
  else {
    FUN_00810174(param_1,(VARIANTARG *)param_2,(VARIANTARG *)0x8);
    DVar1 = (**(code **)PTR_DAT_008c3f9c)();
    FUN_0080f7dc(DVar1,CONCAT22(extraout_var,*param_2),param_3);
  }
  return;
}

