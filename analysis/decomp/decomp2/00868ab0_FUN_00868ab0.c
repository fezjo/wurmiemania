// 00868ab0 FUN_00868ab0 size=90

void FUN_00868ab0(int *param_1,undefined *param_2,int param_3)

{
  int *piVar1;
  undefined *extraout_EDX;
  undefined *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puVar2 = param_2;
  if (param_3 == 0) {
    puStack_18 = (undefined1 *)0x868ac6;
    param_3 = (**(code **)(*param_1 + 0x18))();
    puVar2 = extraout_EDX;
  }
  puStack_18 = (undefined1 *)0x868ad3;
  piVar1 = (int *)FUN_008678b8(param_2,CONCAT22((short)((uint)puVar2 >> 0x10),0x20));
  puStack_1c = &LAB_00868b0a;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00803d80(param_1,piVar1,param_3);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00868b11;
  puStack_1c = (undefined1 *)0x868b09;
  FUN_00803b84(piVar1);
  return;
}

