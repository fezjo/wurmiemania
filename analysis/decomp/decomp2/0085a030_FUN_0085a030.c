// 0085a030 FUN_0085a030 size=138

void FUN_0085a030(int *param_1,uint *param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 in_ZF;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x85a044;
  FUN_00804d40((uint *)param_1[0x15],param_2);
  if (!(bool)in_ZF) {
    puStack_14 = (undefined1 *)0x85a050;
    FUN_00804988(param_1 + 0x15,param_2);
    if (*(short *)((int)param_1 + 0xfa) == 0) {
      puStack_14 = (undefined1 *)0x85a078;
      piVar1 = FUN_0083417c((int *)PTR_PTR_00834088,'\x01',param_1);
      puStack_14 = (undefined1 *)0x85a085;
      FUN_00846740(piVar1,param_2);
      puStack_18 = &LAB_0085a0b5;
      uStack_1c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_1c;
      puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
      *in_FS_OFFSET = uStack_1c;
      puStack_14 = (undefined1 *)0x85a0bc;
      puStack_18 = (undefined1 *)0x85a0b4;
      FUN_00803b84(piVar1);
      return;
    }
    puStack_14 = (undefined1 *)0x85a068;
    (*(code *)param_1[0x3e])(param_1[0x3f],param_1);
  }
  return;
}

