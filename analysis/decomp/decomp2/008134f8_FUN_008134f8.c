// 008134f8 FUN_008134f8 size=177

void FUN_008134f8(ushort *param_1,BSTR param_2)

{
  VARIANTARG *pVVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  BSTR pOVar3;
  undefined4 uStack_40;
  VARIANTARG *pVStack_3c;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int local_24;
  VARIANTARG local_20;
  int *local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  if (param_2 != (BSTR)0x0) {
    param_2[0] = L'\0';
    param_2[1] = L'\0';
  }
  puStack_30 = &LAB_008135b0;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_2;
  iVar2 = FUN_00815094((uint)*param_1,&local_10);
  local_9 = (char)iVar2;
  if (local_9 == '\0') {
    *in_FS_OFFSET = uStack_34;
    puStack_2c = &LAB_008135b7;
    puStack_30 = (undefined1 *)0x8135af;
    FUN_00805040(&local_24);
    return;
  }
  pVStack_3c = (VARIANTARG *)0x81353f;
  VariantInit(&local_20);
  pVStack_3c = (VARIANTARG *)&LAB_00813593;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  (**(code **)(*local_10 + 0x1c))(local_10,&local_20,param_1);
  pOVar3 = local_8;
  FUN_00805150((BSTR)&local_24,(OLECHAR *)local_20.n1._8_4_);
  FUN_0080523c(local_24,1,0x7fffffff,pOVar3);
  pVVar1 = pVStack_3c;
  *in_FS_OFFSET = 8;
  pVStack_3c = (VARIANTARG *)0x81359a;
  uStack_40 = 0x813592;
  FUN_0080fb80(&local_20,8,pVVar1);
  return;
}

