// 0082ff00 FUN_0082ff00 size=159

void FUN_0082ff00(uint *param_1,byte param_2,ushort param_3,undefined4 *param_4,int param_5,
                 int param_6,undefined4 param_7)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x82ff21;
  piVar1 = (int *)FUN_0082f938(param_1,param_2,param_3);
  puStack_20 = &LAB_0082ff9f;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00839a24((int)piVar1,param_7);
  FUN_00804988(piVar1 + 0x8f,param_4);
  if (-1 < param_6) {
    FUN_0083982c(piVar1,param_6);
  }
  if (-1 < param_5) {
    FUN_00839850(piVar1,param_5);
  }
  if ((param_5 < 0) && (param_6 < 0)) {
    FUN_00853c68((int)piVar1,'\x04');
  }
  (**(code **)(*piVar1 + 0xec))();
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0082ffa6;
  puStack_20 = (undefined1 *)0x82ff9e;
  FUN_00803b84(piVar1);
  return;
}

