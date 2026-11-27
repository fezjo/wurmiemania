// 00810bd8 FUN_00810bd8 size=146

uint FUN_00810bd8(VARIANTARG *param_1,undefined4 param_2)

{
  uint uVar1;
  undefined2 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  uVar2 = (undefined2)((uint)param_1 >> 0x10);
  switch((param_1->n1).n2.vt) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      puStack_18 = (undefined1 *)0x810c3f;
      FUN_0080f348(1,CONCAT22((short)((uint)param_2 >> 0x10),0x12));
    }
    uVar1 = 0;
    break;
  default:
    puStack_1c = &LAB_00810c8d;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    uVar1 = FUN_00810538(param_1);
    if (0xffff < uVar1) {
      thunk_FUN_00802898(uVar1);
    }
    *in_FS_OFFSET = uStack_20;
    break;
  case 0xb:
    uVar1 = CONCAT22(uVar2,(param_1->n1).n2.n3.iVal);
    break;
  case 0x11:
    uVar1 = (uint)(param_1->n1).n2.n3.bVal;
    break;
  case 0x12:
    uVar1 = CONCAT22(uVar2,(param_1->n1).n2.n3.iVal);
  }
  return uVar1;
}

