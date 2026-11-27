// 00810538 FUN_00810538 size=899

uint FUN_00810538(VARIANTARG *param_1)

{
  ushort uVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  ULONG local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = &LAB_00810959;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar1 = (param_1->n1).n2.vt;
  local_8 = param_1;
  switch(uVar1) {
  case 0:
    local_c = 0;
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0080f348(CONCAT22((short)((uint)param_1 >> 0x10),1),3);
    }
    local_c = 0;
    break;
  case 2:
    local_c = (int)(param_1->n1).n2.n3.iVal;
    break;
  case 3:
    local_c = (param_1->n1).n2.n3.ulVal;
    break;
  case 4:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_00802b54();
    if ((int)local_c >> 0x1f != extraout_EDX) {
      local_c = thunk_FUN_00802898(local_c);
    }
    break;
  case 5:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_00802b54();
    if ((int)local_c >> 0x1f != extraout_EDX_00) {
      local_c = thunk_FUN_00802898(local_c);
    }
    break;
  case 6:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_00802b54();
    if ((int)local_c >> 0x1f != extraout_EDX_01) {
      local_c = thunk_FUN_00802898(local_c);
    }
    break;
  case 7:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_00802b54();
    if ((int)local_c >> 0x1f != extraout_EDX_02) {
      local_c = thunk_FUN_00802898(local_c);
    }
    break;
  case 8:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_008103a0(param_1);
    break;
  case 9:
  case 0xd:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_00810454((undefined2 *)param_1);
    break;
  default:
    if (uVar1 == 0x100) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      local_c = FUN_008103a0(param_1);
    }
    else if (uVar1 == 0x101) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      local_c = FUN_00810490(param_1);
    }
    else if ((uVar1 & 0x4000) == 0) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      iVar4 = FUN_008104f4((undefined2 *)param_1,&local_c);
      if ((char)iVar4 == '\0') {
        local_c = FUN_00810454((undefined2 *)local_8);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_00810454((undefined2 *)param_1);
        break;
      case 2:
        local_c = (ULONG)*(param_1->n1).n2.n3.bstrVal;
        break;
      case 3:
        local_c = *(param_1->n1).n2.n3.pulVal;
        break;
      case 4:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_00802b54();
        if ((int)local_c >> 0x1f != extraout_EDX_03) {
          local_c = thunk_FUN_00802898(local_c);
        }
        break;
      case 5:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_00802b54();
        if ((int)local_c >> 0x1f != extraout_EDX_04) {
          local_c = thunk_FUN_00802898(local_c);
        }
        break;
      case 6:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_00802b54();
        if ((int)local_c >> 0x1f != extraout_EDX_05) {
          local_c = thunk_FUN_00802898(local_c);
        }
        break;
      case 7:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_00802b54();
        if ((int)local_c >> 0x1f != extraout_EDX_06) {
          local_c = thunk_FUN_00802898(local_c);
        }
        break;
      case 8:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_008103a0(param_1);
        break;
      case 0xb:
        local_c = (ULONG)*(param_1->n1).n2.n3.bstrVal;
        break;
      case 0xc:
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        local_c = FUN_00810538((VARIANTARG *)(param_1->n1).n2.n3.punkVal);
        break;
      case 0x10:
        local_c = (ULONG)*(param_1->n1).n2.n3.pcVal;
        break;
      case 0x11:
        local_c = (ULONG)*(param_1->n1).n2.n3.pbVal;
        break;
      case 0x12:
        local_c = (ULONG)((param_1->n1).n2.n3.parray)->cDims;
        break;
      case 0x13:
        uVar3 = *(param_1->n1).n2.n3.pulVal;
        if ((int)uVar3 < 0) {
          puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        local_c = uVar3;
        break;
      case 0x14:
        puVar2 = (param_1->n1).n2.n3.pulVal;
        uVar3 = *puVar2;
        if ((int)uVar3 >> 0x1f != puVar2[1]) {
          puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
          uVar3 = thunk_FUN_00802898(uVar3);
        }
        local_c = uVar3;
      }
    }
    break;
  case 0xb:
    local_c = (int)(param_1->n1).n2.n3.iVal;
    break;
  case 0xc:
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    local_c = FUN_00810538((VARIANTARG *)(param_1->n1).n2.n3.punkVal);
    break;
  case 0x10:
    local_c = (int)(param_1->n1).n2.n3.cVal;
    break;
  case 0x11:
    local_c = (uint)(param_1->n1).n2.n3.bVal;
    break;
  case 0x12:
    local_c = (uint)(param_1->n1).n2.n3.uiVal;
    break;
  case 0x13:
    uVar3 = (param_1->n1).n2.n3.ulVal;
    if ((int)uVar3 < 0) {
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    local_c = uVar3;
    break;
  case 0x14:
    uVar3 = (param_1->n1).n2.n3.ulVal;
    if ((IRecordInfo *)((int)uVar3 >> 0x1f) != (param_1->n1).n2.n3.brecVal.pRecInfo) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    local_c = uVar3;
  }
  *in_FS_OFFSET = uStack_24;
  return local_c;
}

