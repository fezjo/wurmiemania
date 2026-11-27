// 0080f988 FUN_0080f988 size=380

/* WARNING: Type propagation algorithm not settling */

void FUN_0080f988(VARIANTARG *param_1,undefined4 param_2,VARIANTARG *param_3)

{
  uint uVar1;
  DWORD DVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  VARIANTARG *extraout_ECX;
  VARIANTARG *extraout_ECX_00;
  VARIANTARG *extraout_ECX_01;
  undefined1 *extraout_ECX_02;
  VARIANTARG *pVVar6;
  VARIANTARG *pVVar7;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  VARIANTARG *extraout_EDX_02;
  int iVar8;
  VARIANTARG *local_318;
  uint local_314;
  int local_310;
  SAFEARRAY *local_30c;
  VARIANTARG *local_308;
  undefined4 local_304;
  undefined4 local_300 [127];
  VARIANTARG local_104 [16];
  
  local_308 = param_1;
  if (((param_1->n1).n2.vt & 0x2000) == 0) {
    FUN_0080f7d0(0x80070057);
    param_3 = extraout_ECX;
  }
  if (((local_308->n1).n2.vt & 0xfff) == 0xc) {
    if (((local_308->n1).n2.vt & 0x4000) == 0) {
      local_30c = *(SAFEARRAY **)((int)&(local_308->n1).n2 + 8);
    }
    else {
      local_30c = (SAFEARRAY *)**(int **)((int)&(local_308->n1).n2 + 8);
    }
    uVar1 = (uint)local_30c->cDims;
    pVVar7 = local_308;
    local_314 = uVar1;
    if (-1 < (int)(uVar1 - 1)) {
      iVar8 = 0;
      puVar3 = &local_304;
      do {
        DVar2 = SafeArrayGetLBound(local_30c,iVar8 + 1,puVar3 + 1);
        FUN_0080f7d0(DVar2);
        DVar2 = SafeArrayGetUBound(local_30c,iVar8 + 1,&local_310);
        FUN_0080f7d0(DVar2);
        pVVar7 = (VARIANTARG *)((local_310 - puVar3[1]) + 1);
        *puVar3 = pVVar7;
        iVar8 = iVar8 + 1;
        puVar3 = puVar3 + 2;
        uVar1 = uVar1 - 1;
        param_3 = extraout_ECX_00;
      } while (uVar1 != 0);
    }
    if (-1 < (int)(local_314 - 1)) {
      puVar3 = local_300;
      pVVar7 = local_104;
      uVar1 = local_314;
      do {
        param_3 = (VARIANTARG *)*puVar3;
        *(VARIANTARG **)&(pVVar7->n1).n2 = param_3;
        pVVar7 = (VARIANTARG *)((int)&(pVVar7->n1).n2 + 4);
        puVar3 = puVar3 + 2;
        uVar1 = uVar1 - 1;
      } while (uVar1 != 0);
    }
    do {
      iVar8 = local_314 - 1;
      pVVar6 = local_104 + 0x10;
      uVar4 = FUN_0080f8fc(iVar8,pVVar7,param_3,(int)(local_104 + 0x10));
      uVar5 = extraout_EDX;
      if ((char)uVar4 != '\0') {
        DVar2 = SafeArrayPtrOfIndex(local_30c,(LONG *)local_104,&local_318);
        FUN_0080f7d0(DVar2);
        FUN_0080fb80(local_318,extraout_EDX_00,extraout_ECX_01);
        pVVar6 = (VARIANTARG *)extraout_ECX_02;
        uVar5 = extraout_EDX_01;
      }
      param_3 = local_104 + 0x10;
      uVar5 = FUN_0080f92c(iVar8,uVar5,pVVar6,(int)(local_104 + 0x10));
      pVVar7 = extraout_EDX_02;
    } while ((char)uVar5 != '\0');
  }
  DVar2 = VariantClear(local_308);
  FUN_0080f7d0(DVar2);
  return;
}

