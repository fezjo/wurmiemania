// 008797ec FUN_008797ec size=70

void FUN_008797ec(int param_1,int param_2)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x879801;
  piVar1 = (int *)FUN_008684fc((int *)PTR_PTR_00868134,'\x01',param_2);
  puStack_14 = &LAB_00879832;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00878ec0(param_1,piVar1);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00879839;
  puStack_14 = (undefined1 *)0x879831;
  FUN_00803b84(piVar1);
  return;
}

