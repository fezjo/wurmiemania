// 00812ce4 FUN_00812ce4 size=157

void FUN_00812ce4(undefined2 *param_1,int *param_2)

{
  DWORD DVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int *in_FS_OFFSET;
  LPCWSTR *ppWVar2;
  int iStack_3c;
  undefined1 *puStack_38;
  int iStack_30;
  undefined1 *puStack_2c;
  int iStack_28;
  int local_1c;
  LPCWSTR local_18;
  VARIANTARG local_14;
  
  iStack_28 = (int)register0x00000010 + -4;
  local_18 = (LPCWSTR)0x0;
  local_1c = 0;
  puStack_2c = &LAB_00812da3;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  puStack_38 = (undefined1 *)0x812d0f;
  VariantInit(&local_14);
  puStack_38 = &LAB_00812d81;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  DVar1 = (**(code **)PTR_DAT_008c3f9c)();
  FUN_0080f7dc(DVar1,CONCAT22(extraout_var_00,*param_1),CONCAT22(extraout_var,0x100));
  ppWVar2 = &local_18;
  FUN_00805150((BSTR)&local_1c,(OLECHAR *)local_14.n1._8_4_);
  FUN_0080523c(local_1c,1,0x7fffffff,(BSTR)ppWVar2);
  FUN_00804bbc(param_2,local_18);
  *in_FS_OFFSET = (int)&local_14;
  FUN_0080fb80(&local_14,&local_14,(VARIANTARG *)0x400);
  return;
}

