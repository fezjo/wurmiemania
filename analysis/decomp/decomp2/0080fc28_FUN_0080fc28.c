// 0080fc28 FUN_0080fc28 size=458

void FUN_0080fc28(VARIANTARG *param_1,VARIANTARG *param_2,undefined *param_3)

{
  ushort uVar1;
  uint uVar2;
  DWORD DVar3;
  SAFEARRAY *psa;
  LONG *pLVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  VARIANTARG *extraout_ECX;
  VARIANTARG *extraout_ECX_00;
  VARIANTARG *pVVar7;
  undefined1 *extraout_ECX_01;
  LONG *pLVar8;
  undefined1 *extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  LONG *extraout_EDX_01;
  LONG *pLVar9;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  LONG *extraout_EDX_04;
  SAFEARRAYBOUND *pSVar10;
  int iVar11;
  void *local_320;
  void *local_31c;
  SAFEARRAY *local_318;
  uint local_314;
  int local_310;
  code *local_30c;
  VARIANTARG *local_308;
  SAFEARRAYBOUND local_304 [64];
  LONG local_104 [64];
  
  local_30c = (code *)param_3;
  local_308 = param_1;
  if (((param_2->n1).n2.vt & 0x2000) == 0) {
    FUN_0080f7d0(0x80070057);
  }
  uVar1 = (param_2->n1).n2.vt;
  if ((uVar1 & 0xfff) == 0xc) {
    if ((uVar1 & 0x4000) == 0) {
      local_318 = (param_2->n1).n2.n3.parray;
    }
    else {
      local_318 = *(param_2->n1).n2.n3.pparray;
    }
    uVar2 = (uint)local_318->cDims;
    local_314 = uVar2;
    if (-1 < (int)(uVar2 - 1)) {
      iVar11 = 0;
      pSVar10 = local_304;
      do {
        DVar3 = SafeArrayGetLBound(local_318,iVar11 + 1,&pSVar10->lLbound);
        FUN_0080f7d0(DVar3);
        DVar3 = SafeArrayGetUBound(local_318,iVar11 + 1,&local_310);
        FUN_0080f7d0(DVar3);
        pSVar10->cElements = (local_310 - pSVar10->lLbound) + 1;
        iVar11 = iVar11 + 1;
        pSVar10 = pSVar10 + 1;
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
    psa = SafeArrayCreate(0xc,local_314,local_304);
    pVVar7 = extraout_ECX;
    uVar6 = extraout_EDX;
    if (psa == (SAFEARRAY *)0x0) {
      FUN_0080f528();
      pVVar7 = extraout_ECX_00;
      uVar6 = extraout_EDX_00;
    }
    FUN_0080fb80(local_308,uVar6,pVVar7);
    (local_308->n1).n2.vt = 0x200c;
    (local_308->n1).n2.n3.parray = psa;
    pLVar8 = (LONG *)extraout_ECX_01;
    pLVar9 = extraout_EDX_01;
    if (-1 < (int)(local_314 - 1)) {
      pLVar4 = &local_304[0].lLbound;
      pLVar9 = local_104;
      uVar2 = local_314;
      do {
        pLVar8 = (LONG *)*pLVar4;
        *pLVar9 = (LONG)pLVar8;
        pLVar9 = pLVar9 + 1;
        pLVar4 = pLVar4 + 2;
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
    do {
      iVar11 = local_314 - 1;
      pLVar4 = local_104 + 0x40;
      uVar5 = FUN_0080fb9c(iVar11,pLVar9,pLVar8,(int)(local_104 + 0x40));
      uVar6 = extraout_EDX_02;
      if ((char)uVar5 != '\0') {
        DVar3 = SafeArrayPtrOfIndex(local_318,local_104,&local_31c);
        FUN_0080f7d0(DVar3);
        DVar3 = SafeArrayPtrOfIndex(psa,local_104,&local_320);
        FUN_0080f7d0(DVar3);
        (*local_30c)(local_320,local_31c);
        pLVar4 = (LONG *)extraout_ECX_02;
        uVar6 = extraout_EDX_03;
      }
      pLVar8 = local_104 + 0x40;
      uVar6 = FUN_0080fbcc(iVar11,uVar6,pLVar4,(int)(local_104 + 0x40));
      pLVar9 = extraout_EDX_04;
    } while ((char)uVar6 != '\0');
  }
  else {
    DVar3 = VariantCopy(local_308,param_2);
    FUN_0080f7d0(DVar3);
  }
  return;
}

