// 00868b18 FUN_00868b18 size=98

void FUN_00868b18(int *param_1,undefined4 param_2,int *param_3)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x868b35;
  piVar1 = FUN_0081c300((int *)PTR_PTR_008173c4,'\x01',(undefined4 *)0x0);
  puStack_1c = &LAB_00868b7a;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00803d80(param_1,piVar1,param_2);
  FUN_00804988(param_3,(undefined4 *)piVar1[1]);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00868b81;
  puStack_1c = (undefined1 *)0x868b79;
  FUN_00803b84(piVar1);
  return;
}

