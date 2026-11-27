// 008133dc FUN_008133dc size=141

void FUN_008133dc(undefined2 *param_1,BSTR param_2)

{
  DWORD DVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int *in_FS_OFFSET;
  int iStack_38;
  undefined1 *puStack_34;
  int iStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  int local_18;
  VARIANTARG local_14;
  
  iStack_24 = (int)register0x00000010 + -4;
  local_18 = 0;
  puStack_28 = &LAB_00813486;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  puStack_34 = (undefined1 *)0x813404;
  VariantInit(&local_14);
  puStack_34 = &LAB_00813469;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  DVar1 = (**(code **)PTR_DAT_008c3f9c)();
  FUN_0080f7dc(DVar1,CONCAT22(extraout_var_00,*param_1),CONCAT22(extraout_var,8));
  FUN_00805150((BSTR)&local_18,(OLECHAR *)local_14.n1._8_4_);
  FUN_0080523c(local_18,1,0x7fffffff,param_2);
  *in_FS_OFFSET = (int)&local_14;
  FUN_0080fb80(&local_14,&local_14,(VARIANTARG *)0x400);
  return;
}

