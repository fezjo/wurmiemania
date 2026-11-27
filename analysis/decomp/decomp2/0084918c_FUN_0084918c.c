// 0084918c FUN_0084918c size=489

void FUN_0084918c(ushort param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined4 uStack_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  local_10 = (undefined4 *)0x0;
  uVar1 = (uint)param_1;
  uStack_8 = uVar1 << 0x10;
  uVar2 = uStack_8;
  puStack_20 = &LAB_00849375;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uStack_8._2_1_ = (byte)param_1;
  uVar3 = uVar1 & 0xff;
  uStack_8 = uVar2;
  if (uStack_8._2_1_ < 0x2d) {
    if (uVar3 - 8 < 2) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_008049cc((int *)&local_c,*(int *)(&DAT_008c2c58 + (uVar1 & 0xff) * 4));
      goto LAB_00849301;
    }
    if (uVar3 == 0xd) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_008049cc((int *)&local_c,DAT_008c2c84);
      goto LAB_00849301;
    }
    if (uVar3 == 0x1b) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_008049cc((int *)&local_c,DAT_008c2c80);
      goto LAB_00849301;
    }
    if (uVar3 - 0x20 < 9) {
      bVar4 = uStack_8._2_1_ + 4;
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_008049cc((int *)&local_c,*(int *)(&DAT_008c2bf8 + (uint)bVar4 * 4));
      goto LAB_00849301;
    }
  }
  else if (uStack_8._2_1_ < 0x41) {
    if (uVar3 - 0x2d < 2) {
      bVar4 = uStack_8._2_1_ + 0xd;
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_008049cc((int *)&local_c,*(int *)(&DAT_008c2bc4 + (uint)bVar4 * 4));
      goto LAB_00849301;
    }
    if (uVar3 - 0x30 < 10) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00804b1c((int *)&local_c,uVar1 & 0xff);
      goto LAB_00849301;
    }
  }
  else {
    if (uVar3 - 0x41 < 0x1a) {
      FUN_00804b1c((int *)&local_c,uVar1 & 0xff);
      goto LAB_00849301;
    }
    if (uVar3 - 0x60 < 10) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00804b1c((int *)&local_c,(uVar1 & 0xff) - 0x30);
      goto LAB_00849301;
    }
    if (uVar3 - 0x70 < 0x18) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00808c08((uVar1 & 0xff) - 0x6f,(int *)&local_10);
      FUN_00804c40((int *)&local_c,(undefined4 *)&DAT_0084938c,local_10);
      goto LAB_00849301;
    }
  }
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00849138(param_1,(int *)&local_c);
LAB_00849301:
  if (local_c == (undefined4 *)0x0) {
    FUN_00804934(param_2);
  }
  else {
    FUN_00804934(param_2);
    if ((uStack_8 & 0x20000000) != 0) {
      FUN_00804bfc(param_2,DAT_008c2cb4);
    }
    if ((uStack_8 & 0x40000000) != 0) {
      FUN_00804bfc(param_2,DAT_008c2cb8);
    }
    if ((uStack_8 & 0x80000000) != 0) {
      FUN_00804bfc(param_2,DAT_008c2cbc);
    }
    FUN_00804bfc(param_2,local_c);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0084937c;
  puStack_20 = (undefined1 *)0x849374;
  FUN_00804958((int *)&local_10,2);
  return;
}

