// 00884c90 FUN_00884c90 size=108

void FUN_00884c90(int *param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_144;
  undefined1 *puStack_140;
  undefined1 *puStack_13c;
  undefined4 uStack_138;
  undefined1 *puStack_134;
  undefined1 *puStack_130;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  
  puStack_124 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_130 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_13c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_128 = &LAB_00884d9c;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  puStack_134 = &LAB_00884d0d;
  uStack_138 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_138;
  *(undefined1 *)(param_1 + 0x15) = 1;
  puStack_140 = &LAB_00884cfc;
  uStack_144 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_144;
  FUN_00803d80(param_1,param_2,0);
  *in_FS_OFFSET = uStack_144;
  *(undefined1 *)(param_1 + 0x15) = 0;
  return;
}

