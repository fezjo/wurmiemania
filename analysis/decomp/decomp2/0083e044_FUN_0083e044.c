// 0083e044 FUN_0083e044 size=71

void FUN_0083e044(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_1c = &LAB_0083e09c;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_28 = &LAB_0083e08b;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  (**(code **)(param_1 + 0x38))(*(undefined4 *)(param_1 + 0x3c));
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0083e092;
  puStack_28 = (undefined1 *)0x83e085;
  FUN_00838ae4();
  puStack_28 = (undefined1 *)0x83e08a;
  FUN_00828f0c();
  return;
}

