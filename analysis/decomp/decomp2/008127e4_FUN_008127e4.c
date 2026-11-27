// 008127e4 FUN_008127e4 size=797

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008127e4(VARIANTARG *param_1,undefined4 param_2,undefined4 param_3)

{
  ushort uVar1;
  uint uVar2;
  double dVar3;
  undefined2 uVar5;
  int iVar4;
  undefined4 uVar6;
  ULONG local_18 [5];
  
  uVar1 = (param_1->n1).n2.vt;
  uVar5 = (undefined2)((uint)param_1 >> 0x10);
  uVar2 = (uint)uVar1;
  switch(uVar2) {
  case 0:
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      FUN_0080f348(CONCAT22(uVar5,1),6);
    }
    break;
  case 2:
    break;
  case 3:
    break;
  case 4:
  case 5:
    FUN_008126e8((undefined2 *)param_1);
    break;
  case 6:
    break;
  case 7:
    FUN_008126e8((undefined2 *)param_1);
    break;
  case 8:
    FUN_008125cc(param_1);
    break;
  case 9:
  case 0xd:
    FUN_008126e8((undefined2 *)param_1);
    break;
  default:
    if (uVar1 == 0x100) {
      FUN_008125cc(param_1);
    }
    else {
      uVar6 = CONCAT22(uVar5,uVar1 - 0x101);
      if ((ushort)(uVar1 - 0x101) == 0) {
        FUN_00812734(param_1);
      }
      else if ((uVar1 & 0x4000) == 0) {
        iVar4 = FUN_00812798((undefined2 *)param_1,local_18);
        if ((char)iVar4 == '\0') {
          FUN_008126e8((undefined2 *)param_1);
        }
      }
      else {
        switch(uVar1 & 0xbfff) {
        default:
          FUN_008126e8((undefined2 *)param_1);
          break;
        case 2:
          break;
        case 3:
          break;
        case 4:
        case 5:
          FUN_008126e8((undefined2 *)param_1);
          break;
        case 6:
          break;
        case 7:
          FUN_008126e8((undefined2 *)param_1);
          break;
        case 8:
          FUN_008125cc(param_1);
          break;
        case 0xb:
          break;
        case 0xc:
          FUN_008127e4((VARIANTARG *)(param_1->n1).n2.n3.punkVal,uVar6,param_3);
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
          dVar3 = (double)(longlong)*(param_1->n1).n2.n3.pllVal;
          FUN_00812688((undefined2 *)param_1,uVar6,param_3,SUB84(dVar3,0),
                       (int)((ulonglong)dVar3 >> 0x20));
        }
      }
    }
    break;
  case 0xb:
    break;
  case 0xc:
    FUN_008127e4((VARIANTARG *)(param_1->n1).n2.n3.punkVal,uVar2,param_3);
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
    dVar3 = (double)(longlong)(param_1->n1).n2.n3.llVal;
    FUN_00812688((undefined2 *)param_1,uVar2,param_3,SUB84(dVar3,0),(int)((ulonglong)dVar3 >> 0x20))
    ;
  }
  return;
}

