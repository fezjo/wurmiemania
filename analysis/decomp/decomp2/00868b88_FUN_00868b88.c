// 00868b88 FUN_00868b88 size=79

void FUN_00868b88(int *param_1,undefined4 *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x868ba0;
  piVar1 = FUN_0081c300((int *)PTR_PTR_008173c4,'\x01',param_2);
  puStack_18 = &LAB_00868bd7;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00803d80(param_1,piVar1,param_3);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00868bde;
  puStack_18 = (undefined1 *)0x868bd6;
  FUN_00803b84(piVar1);
  return;
}

