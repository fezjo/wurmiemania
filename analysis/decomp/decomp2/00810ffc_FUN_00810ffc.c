// 00810ffc FUN_00810ffc size=881

uint FUN_00810ffc(VARIANTARG *param_1)

{
  ushort uVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  ULONG local_14 [3];
  VARIANTARG *local_8;
  
  puStack_24 = (undefined1 *)(local_14 + 4);
  puStack_28 = &LAB_00811408;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uVar1 = (param_1->n1).n2.vt;
  local_8 = param_1;
  switch(uVar1) {
  case 0:
    local_14[0] = 0;
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      puStack_24 = (undefined1 *)(local_14 + 4);
      FUN_0080f348(CONCAT22((short)((uint)param_1 >> 0x10),1),0x14);
    }
    local_14[0] = 0;
    break;
  case 2:
    local_14[0] = (ULONG)(param_1->n1).n2.n3.iVal;
    break;
  case 3:
    local_14[0] = (param_1->n1).n2.n3.ulVal;
    break;
  case 4:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_00802b54();
    break;
  case 5:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_00802b54();
    break;
  case 6:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_00802b54();
    break;
  case 7:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_00802b54();
    break;
  case 8:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_00810e44(param_1);
    break;
  case 9:
  case 0xd:
    puStack_24 = (undefined1 *)(local_14 + 4);
    local_14[0] = FUN_00810d98(param_1);
    break;
  default:
    if (uVar1 == 0x100) {
      puStack_24 = (undefined1 *)(local_14 + 4);
      local_14[0] = FUN_00810e44(param_1);
    }
    else if (uVar1 == 0x101) {
      puStack_24 = (undefined1 *)(local_14 + 4);
      local_14[0] = FUN_00810f44(param_1);
    }
    else if ((uVar1 & 0x4000) == 0) {
      puStack_24 = (undefined1 *)(local_14 + 4);
      iVar2 = FUN_00810fb0((undefined2 *)param_1,local_14);
      if ((char)iVar2 == '\0') {
        local_14[0] = FUN_00810d98(local_8);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_00810d98(param_1);
        break;
      case 2:
        local_14[0] = (ULONG)*(param_1->n1).n2.n3.bstrVal;
        break;
      case 3:
        local_14[0] = *(param_1->n1).n2.n3.pulVal;
        break;
      case 4:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_00802b54();
        break;
      case 5:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_00802b54();
        break;
      case 6:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_00802b54();
        break;
      case 7:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_00802b54();
        break;
      case 8:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_00810e44(param_1);
        break;
      case 0xb:
        local_14[0] = (ULONG)*(param_1->n1).n2.n3.bstrVal;
        break;
      case 0xc:
        puStack_24 = (undefined1 *)(local_14 + 4);
        local_14[0] = FUN_00810ffc((VARIANTARG *)(param_1->n1).n2.n3.punkVal);
        break;
      case 0x10:
        local_14[0] = (ULONG)*(param_1->n1).n2.n3.pcVal;
        break;
      case 0x11:
        local_14[0] = (ULONG)*(param_1->n1).n2.n3.pbVal;
        break;
      case 0x12:
        local_14[0] = (ULONG)((param_1->n1).n2.n3.parray)->cDims;
        break;
      case 0x13:
        local_14[0] = *(param_1->n1).n2.n3.pulVal;
        break;
      case 0x14:
        local_14[0] = *(param_1->n1).n2.n3.pulVal;
      }
    }
    break;
  case 0xb:
    local_14[0] = (ULONG)(param_1->n1).n2.n3.iVal;
    break;
  case 0xc:
    local_14[0] = FUN_00810ffc((VARIANTARG *)(param_1->n1).n2.n3.punkVal);
    break;
  case 0x10:
    local_14[0] = (ULONG)(param_1->n1).n2.n3.cVal;
    break;
  case 0x11:
    local_14[0] = (ULONG)(param_1->n1).n2.n3.bVal;
    break;
  case 0x12:
    local_14[0] = (ULONG)(param_1->n1).n2.n3.uiVal;
    break;
  case 0x13:
    local_14[0] = (param_1->n1).n2.n3.ulVal;
    break;
  case 0x14:
    local_14[0] = (param_1->n1).n2.n3.ulVal;
  }
  *in_FS_OFFSET = uStack_2c;
  return local_14[0];
}

