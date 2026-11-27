// 008115f8 FUN_008115f8 size=668

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_008115f8(VARIANTARG *param_1,undefined4 param_2,uint param_3)

{
  float fVar1;
  double dVar2;
  ushort uVar3;
  float *pfVar4;
  longlong *plVar5;
  double *pdVar6;
  int *piVar7;
  double dVar8;
  undefined2 uVar10;
  BSTR pOVar9;
  bool bVar11;
  uint local_8;
  
  uVar3 = (param_1->n1).n2.vt;
  uVar10 = (undefined2)((uint)param_1 >> 0x10);
  pOVar9 = (BSTR)CONCAT22(uVar10,uVar3);
  local_8 = param_3;
  switch((uint)uVar3) {
  case 0:
    local_8 = 0;
    break;
  case 1:
    if (DAT_008c2350 != '\0') {
      pOVar9 = (BSTR)FUN_0080f348(CONCAT22(uVar10,1),0xb);
    }
    local_8 = 0;
    break;
  case 2:
    local_8 = (uint)((param_1->n1).n2.n3.iVal != 0);
    break;
  case 3:
    local_8 = (uint)((param_1->n1).n2.n3.lVal != 0);
    break;
  case 4:
    fVar1 = (param_1->n1).n2.n3.fltVal;
    pOVar9 = (BSTR)CONCAT22(uVar10,(ushort)(fVar1 < _DAT_0081193c) << 8 |
                                   (ushort)(NAN(fVar1) || NAN(_DAT_0081193c)) << 10 |
                                   (ushort)(fVar1 == _DAT_0081193c) << 0xe);
    local_8 = (uint)((fVar1 == _DAT_0081193c) == 0);
    break;
  case 5:
    dVar2 = *(double *)((int)&param_1->n1 + 8);
    dVar8 = (double)_DAT_0081193c;
    pOVar9 = (BSTR)CONCAT22(uVar10,(ushort)(dVar2 < dVar8) << 8 |
                                   (ushort)(NAN(dVar2) || NAN(dVar8)) << 10 |
                                   (ushort)(dVar2 == dVar8) << 0xe);
    local_8 = (uint)((dVar2 == dVar8) == 0);
    break;
  case 6:
    fVar1 = (float)(longlong)(param_1->n1).n2.n3.llVal;
    pOVar9 = (BSTR)CONCAT22(uVar10,(ushort)(fVar1 < _DAT_0081193c) << 8 |
                                   (ushort)(NAN(fVar1) || NAN(_DAT_0081193c)) << 10 |
                                   (ushort)(fVar1 == _DAT_0081193c) << 0xe);
    local_8 = (uint)((fVar1 == _DAT_0081193c) == 0);
    break;
  case 7:
    dVar2 = *(double *)((int)&param_1->n1 + 8);
    dVar8 = (double)_DAT_0081193c;
    pOVar9 = (BSTR)CONCAT22(uVar10,(ushort)(dVar2 < dVar8) << 8 |
                                   (ushort)(NAN(dVar2) || NAN(dVar8)) << 10 |
                                   (ushort)(dVar2 == dVar8) << 0xe);
    local_8 = (uint)((dVar2 == dVar8) == 0);
    break;
  case 8:
    pOVar9 = (BSTR)FUN_00811440(param_1);
    local_8 = (uint)pOVar9 & 0xff;
    break;
  case 9:
  case 0xd:
    pOVar9 = (BSTR)FUN_00811508((undefined2 *)param_1);
    local_8 = (uint)pOVar9 & 0xff;
    break;
  default:
    if (uVar3 == 0x100) {
      pOVar9 = (BSTR)FUN_00811440(param_1);
      local_8 = (uint)pOVar9 & 0xff;
    }
    else if ((ushort)(uVar3 - 0x101) == 0) {
      pOVar9 = (BSTR)FUN_00811548(param_1);
      local_8 = (uint)pOVar9 & 0xff;
    }
    else if ((uVar3 & 0x4000) == 0) {
      pOVar9 = (BSTR)FUN_008115ac((undefined2 *)param_1,(char *)&local_8);
      if ((char)pOVar9 == '\0') {
        pOVar9 = (BSTR)FUN_00811508((undefined2 *)param_1);
        local_8 = (uint)pOVar9 & 0xff;
      }
    }
    else {
      switch(uVar3 & 0xbfff) {
      default:
        pOVar9 = (BSTR)FUN_00811508((undefined2 *)param_1);
        local_8 = (uint)pOVar9 & 0xff;
        break;
      case 2:
        pOVar9 = (param_1->n1).n2.n3.bstrVal;
        local_8 = (uint)(*pOVar9 != L'\0');
        break;
      case 3:
        pOVar9 = (BSTR)(param_1->n1).n2.n3.plVal;
        local_8 = (uint)(*(int *)pOVar9 != 0);
        break;
      case 4:
        pfVar4 = (param_1->n1).n2.n3.pfltVal;
        fVar1 = *pfVar4;
        pOVar9 = (BSTR)CONCAT22((short)((uint)pfVar4 >> 0x10),
                                (ushort)(fVar1 < _DAT_0081193c) << 8 |
                                (ushort)(NAN(fVar1) || NAN(_DAT_0081193c)) << 10 |
                                (ushort)(fVar1 == _DAT_0081193c) << 0xe);
        local_8 = (uint)((fVar1 == _DAT_0081193c) == 0);
        break;
      case 5:
        pdVar6 = (param_1->n1).n2.n3.pllVal;
        dVar2 = *pdVar6;
        dVar8 = (double)_DAT_0081193c;
        pOVar9 = (BSTR)CONCAT22((short)((uint)pdVar6 >> 0x10),
                                (ushort)(dVar2 < dVar8) << 8 |
                                (ushort)(NAN(dVar2) || NAN(dVar8)) << 10 |
                                (ushort)(dVar2 == dVar8) << 0xe);
        local_8 = (uint)((dVar2 == dVar8) == 0);
        break;
      case 6:
        plVar5 = (longlong *)(param_1->n1).n2.n3.lVal;
        fVar1 = (float)*plVar5;
        pOVar9 = (BSTR)CONCAT22((short)((uint)plVar5 >> 0x10),
                                (ushort)(fVar1 < _DAT_0081193c) << 8 |
                                (ushort)(NAN(fVar1) || NAN(_DAT_0081193c)) << 10 |
                                (ushort)(fVar1 == _DAT_0081193c) << 0xe);
        local_8 = (uint)((fVar1 == _DAT_0081193c) == 0);
        break;
      case 7:
        pdVar6 = (param_1->n1).n2.n3.pllVal;
        dVar2 = *pdVar6;
        dVar8 = (double)_DAT_0081193c;
        pOVar9 = (BSTR)CONCAT22((short)((uint)pdVar6 >> 0x10),
                                (ushort)(dVar2 < dVar8) << 8 |
                                (ushort)(NAN(dVar2) || NAN(dVar8)) << 10 |
                                (ushort)(dVar2 == dVar8) << 0xe);
        local_8 = (uint)((dVar2 == dVar8) == 0);
        break;
      case 8:
        pOVar9 = (BSTR)FUN_00811440(param_1);
        local_8 = (uint)pOVar9 & 0xff;
        break;
      case 0xb:
        pOVar9 = (BSTR)0x0;
        local_8 = (uint)(*(param_1->n1).n2.n3.bstrVal != L'\0');
        break;
      case 0xc:
        pOVar9 = (BSTR)FUN_008115f8((VARIANTARG *)(param_1->n1).n2.n3.punkVal,
                                    CONCAT22(uVar10,uVar3 - 0x101),param_3);
        local_8 = (uint)pOVar9 & 0xff;
        break;
      case 0x10:
        pOVar9 = (BSTR)(param_1->n1).n2.n3.pbVal;
        local_8 = (uint)((char)*pOVar9 != '\0');
        break;
      case 0x11:
        pOVar9 = (BSTR)(param_1->n1).n2.n3.pbVal;
        local_8 = (uint)((char)*pOVar9 != '\0');
        break;
      case 0x12:
        pOVar9 = (param_1->n1).n2.n3.bstrVal;
        local_8 = (uint)(*pOVar9 != L'\0');
        break;
      case 0x13:
        pOVar9 = (BSTR)(param_1->n1).n2.n3.plVal;
        local_8 = (uint)(*(int *)pOVar9 != 0);
        break;
      case 0x14:
        piVar7 = (param_1->n1).n2.n3.plVal;
        bVar11 = false;
        if (piVar7[1] == 0) {
          bVar11 = *piVar7 == 0;
        }
        pOVar9 = (BSTR)CONCAT31((int3)((uint)piVar7 >> 8),!bVar11);
        local_8 = (uint)!bVar11;
      }
    }
    break;
  case 0xb:
    pOVar9 = (BSTR)0x0;
    local_8 = (uint)((param_1->n1).n2.n3.iVal != 0);
    break;
  case 0xc:
    pOVar9 = (BSTR)FUN_008115f8((VARIANTARG *)(param_1->n1).n2.n3.punkVal,(uint)uVar3,param_3);
    local_8 = (uint)pOVar9 & 0xff;
    break;
  case 0x10:
    local_8 = (uint)((param_1->n1).n2.n3.bVal != '\0');
    break;
  case 0x11:
    local_8 = (uint)((param_1->n1).n2.n3.bVal != '\0');
    break;
  case 0x12:
    local_8 = (uint)((param_1->n1).n2.n3.iVal != 0);
    break;
  case 0x13:
    local_8 = (uint)((param_1->n1).n2.n3.lVal != 0);
    break;
  case 0x14:
    bVar11 = false;
    if ((param_1->n1).n2.n3.brecVal.pRecInfo == (IRecordInfo *)0x0) {
      bVar11 = (param_1->n1).n2.n3.lVal == 0;
    }
    pOVar9 = (BSTR)CONCAT31((int3)((uint)pOVar9 >> 8),!bVar11);
    local_8 = (uint)!bVar11;
  }
  return CONCAT31((int3)((uint)pOVar9 >> 8),(undefined1)local_8);
}

