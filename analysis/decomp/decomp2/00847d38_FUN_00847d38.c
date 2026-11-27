// 00847d38 FUN_00847d38 size=96

void FUN_00847d38(int *param_1,int param_2)

{
  IStream *pIVar1;
  IStream *pstm;
  HIMAGELIST p_Var2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  
  puStack_28 = (undefined1 *)0x847d57;
  pIVar1 = (IStream *)FUN_00822584((int *)PTR_PTR_008175d8,'\x01',param_2,0);
  puStack_28 = &LAB_00847d98;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  pstm = pIVar1;
  if (pIVar1 != (IStream *)0x0) {
    pstm = pIVar1 + 5;
  }
  p_Var2 = ImageList_Read(pstm);
  FUN_00846ea8(param_1,p_Var2);
  *in_FS_OFFSET = uStack_2c;
  puStack_28 = (undefined1 *)0x847d97;
  FUN_00803b84((int *)pIVar1);
  return;
}

