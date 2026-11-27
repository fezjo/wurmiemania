// 008c0828 FUN_008c0828 size=384

void FUN_008c0828(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  uint *local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (uint *)0x0;
  puStack_14 = &LAB_008c09f0;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  local_8 = FUN_0080317c(0x12);
  switch(local_8) {
  case 0:
    FUN_008049cc((int *)&local_c,0x8c0a04);
    break;
  case 1:
    FUN_008049cc((int *)&local_c,0x8c0a18);
    break;
  case 2:
    FUN_008049cc((int *)&local_c,0x8c0a30);
    break;
  case 3:
    FUN_008049cc((int *)&local_c,0x8c0a48);
    break;
  case 4:
    FUN_008049cc((int *)&local_c,0x8c0a60);
    break;
  case 5:
    FUN_008049cc((int *)&local_c,0x8c0a74);
    break;
  case 6:
    FUN_008049cc((int *)&local_c,0x8c0a88);
    break;
  case 7:
    FUN_008049cc((int *)&local_c,0x8c0a9c);
    break;
  case 8:
    FUN_008049cc((int *)&local_c,0x8c0ab0);
    break;
  case 9:
    FUN_008049cc((int *)&local_c,0x8c0ac4);
    break;
  case 10:
    FUN_008049cc((int *)&local_c,0x8c0ad8);
    break;
  case 0xb:
    FUN_008049cc((int *)&local_c,0x8c0aec);
    break;
  case 0xc:
    FUN_008049cc((int *)&local_c,0x8c0b00);
    break;
  case 0xd:
    FUN_008049cc((int *)&local_c,0x8c0b14);
    break;
  case 0xe:
    FUN_008049cc((int *)&local_c,0x8c0b2c);
    break;
  case 0xf:
    FUN_008049cc((int *)&local_c,0x8c0b40);
    break;
  case 0x10:
    FUN_008049cc((int *)&local_c,0x8c0b54);
    break;
  case 0x11:
    FUN_008049cc((int *)&local_c,0x8c0b68);
  }
  FUN_008c0718(local_c,0);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_008c09f7;
  puStack_14 = (undefined1 *)0x8c09ef;
  FUN_00804934((int *)&local_c);
  return;
}

