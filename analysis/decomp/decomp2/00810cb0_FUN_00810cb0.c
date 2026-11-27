// 00810cb0 FUN_00810cb0 size=157

uint FUN_00810cb0(VARIANTARG *param_1,undefined4 param_2)

{
  ULONG UVar1;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  switch((param_1->n1).n2.vt) {
  case 0:
    UVar1 = 0;
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      puStack_18 = (undefined1 *)0x810d23;
      FUN_0080f348(1,CONCAT22((short)((uint)param_2 >> 0x10),0x13));
    }
    UVar1 = 0;
    break;
  default:
    puStack_1c = &LAB_00810d75;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    UVar1 = FUN_00810ffc(param_1);
    if (extraout_EDX != 0) {
      UVar1 = thunk_FUN_00802898(UVar1);
    }
    *in_FS_OFFSET = uStack_20;
    break;
  case 0xb:
    UVar1 = (ULONG)(param_1->n1).n2.n3.iVal;
    break;
  case 0x11:
    UVar1 = (ULONG)(param_1->n1).n2.n3.bVal;
    break;
  case 0x12:
    UVar1 = (ULONG)(param_1->n1).n2.n3.uiVal;
    break;
  case 0x13:
    UVar1 = (param_1->n1).n2.n3.ulVal;
  }
  return UVar1;
}

