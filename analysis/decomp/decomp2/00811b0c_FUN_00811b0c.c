// 00811b0c FUN_00811b0c size=717

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00811b0c(VARIANTARG *param_1)

{
  ushort uVar1;
  int iVar2;
  ULONG local_18 [5];
  
  uVar1 = (param_1->n1).n2.vt;
  switch(uVar1) {
  case 0:
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      FUN_0080f348(CONCAT22((short)((uint)param_1 >> 0x10),1),5);
    }
    break;
  case 2:
    break;
  case 3:
    break;
  case 4:
    break;
  case 5:
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
    FUN_0081194c(param_1);
    break;
  case 9:
  case 0xd:
    FUN_00811a10((undefined2 *)param_1);
    break;
  default:
    if (uVar1 == 0x100) {
      FUN_0081194c(param_1);
    }
    else if (uVar1 == 0x101) {
      FUN_00811a5c(param_1);
    }
    else if ((uVar1 & 0x4000) == 0) {
      iVar2 = FUN_00811ac0((undefined2 *)param_1,local_18);
      if ((char)iVar2 == '\0') {
        FUN_00811a10((undefined2 *)param_1);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        FUN_00811a10((undefined2 *)param_1);
        break;
      case 2:
        break;
      case 3:
        break;
      case 4:
        break;
      case 5:
        break;
      case 6:
        break;
      case 7:
        break;
      case 8:
        FUN_0081194c(param_1);
        break;
      case 0xb:
        break;
      case 0xc:
        FUN_00811b0c((VARIANTARG *)(param_1->n1).n2.n3.punkVal);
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
    }
    break;
  case 0xb:
    break;
  case 0xc:
    FUN_00811b0c((VARIANTARG *)(param_1->n1).n2.n3.punkVal);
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

