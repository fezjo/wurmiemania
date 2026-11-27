// 00810988 FUN_00810988 size=148

uint FUN_00810988(VARIANTARG *param_1,undefined4 param_2)

{
  VARTYPE VVar1;
  uint uVar2;
  undefined3 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  VVar1 = (param_1->n1).n2.vt;
  if (VVar1 == 0) {
    uVar2 = 0;
  }
  else if (VVar1 == 1) {
    if (DAT_008c2350 != '\0') {
      puStack_18 = (undefined1 *)0x8109c8;
      FUN_0080f348(CONCAT22((short)((uint)param_1 >> 0x10),1),
                   CONCAT22((short)((uint)param_2 >> 0x10),0x10));
    }
    uVar2 = 0;
  }
  else {
    uVar3 = (undefined3)((uint)param_1 >> 8);
    if (VVar1 == 0xb) {
      uVar2 = CONCAT31(uVar3,(param_1->n1).n2.n3.bVal);
    }
    else if (VVar1 == 0x10) {
      uVar2 = CONCAT31(uVar3,(param_1->n1).n2.n3.bVal);
    }
    else {
      puStack_1c = &LAB_00810a14;
      uStack_20 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_20;
      uVar2 = FUN_00810538(param_1);
      if (0xff < uVar2 + 0x80) {
        thunk_FUN_00802898(uVar2);
      }
      *in_FS_OFFSET = uStack_20;
    }
  }
  return uVar2;
}

