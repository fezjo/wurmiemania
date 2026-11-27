// 0086d2e8 FUN_0086d2e8 size=108

undefined4 FUN_0086d2e8(undefined *param_1)

{
  undefined4 uVar1;
  int *piVar2;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x86d2f8;
  uVar1 = FUN_00809110(param_1);
  if ((char)uVar1 == '\0') {
    return 0;
  }
  puStack_18 = (undefined1 *)0x86d307;
  piVar2 = (int *)FUN_008678b8(param_1,CONCAT22(extraout_var,0x40));
  puStack_1c = &LAB_0086d33b;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)*piVar2)();
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x86d350;
  puStack_1c = (undefined1 *)0x86d33a;
  uVar1 = FUN_00803b84(piVar2);
  return uVar1;
}

