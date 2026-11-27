// 00811ea4 FUN_00811ea4 size=283

void FUN_00811ea4(VARIANTARG *param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  switch((param_1->n1).n2.vt) {
  case 0:
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      puStack_28 = (undefined1 *)0x811f3a;
      FUN_0080f348(1,CONCAT22((short)((uint)param_2 >> 0x10),4));
    }
    break;
  case 2:
    break;
  case 3:
    break;
  case 4:
    break;
  default:
    puStack_2c = &LAB_00812009;
    uStack_30 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_30;
    FUN_00811b0c(param_1);
    *in_FS_OFFSET = uStack_30;
    break;
  case 0xb:
    break;
  case 0x10:
    break;
  case 0x11:
    break;
  case 0x12:
    break;
  case 0x13:
    break;
  case 0x14:
  }
  return;
}

