// 00812e98 FUN_00812e98 size=1167

void FUN_00812e98(int *param_1,VARIANTARG *param_2)

{
  ushort uVar1;
  BSTR pOVar2;
  SAFEARRAY *pSVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  undefined4 *unaff_EBX;
  undefined4 *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 *local_7c;
  undefined4 *local_78;
  undefined4 *local_74;
  undefined4 *local_70;
  undefined4 *local_6c;
  undefined4 *local_68;
  undefined4 *local_64;
  LPCWSTR local_60;
  LPCWSTR local_5c;
  LPCWSTR local_58;
  undefined4 *local_54;
  undefined4 *local_50;
  undefined4 *local_4c;
  undefined4 *local_48;
  undefined4 *local_44;
  undefined4 *local_40;
  undefined4 *local_3c;
  undefined4 *local_38;
  undefined4 *local_34;
  undefined4 *puStackY_30;
  undefined4 *in_stack_ffffffd4;
  LPCWSTR in_stack_ffffffd8;
  undefined4 *puVar7;
  undefined4 local_20;
  LPCWSTR local_1c;
  LPCWSTR local_18;
  undefined4 *local_c;
  undefined4 local_8;
  
  local_18 = (LPCWSTR)((int)register0x00000010 + -4);
  iVar6 = 0xf;
  do {
    local_8 = (undefined4 *)0x0;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_1c = (LPCWSTR)&LAB_008133cf;
  local_20 = (LPCWSTR)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  uVar1 = (param_2->n1).n2.vt;
  uVar5 = (uint)uVar1;
  switch(uVar5) {
  case 0:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00804934(param_1);
    break;
  case 1:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    if (DAT_008c2350 != '\0') {
      local_18 = (LPCWSTR)((int)register0x00000010 + -4);
      FUN_0080f348(1,0x100);
    }
    FUN_00804988(param_1,DAT_008c2354);
    break;
  case 2:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00808c08((int)(param_2->n1).n2.n3.iVal,&local_8);
    FUN_00804988(param_1,local_8);
    break;
  case 3:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00808c08((param_2->n1).n2.n3.ulVal,(int *)&local_c);
    FUN_00804988(param_1,local_c);
    break;
  case 4:
    puStackY_30 = (undefined4 *)0x812fa0;
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_0080a10c((int *)((int)register0x00000010 + -0x10),uVar5,0,
                 SUB101((float10)(param_2->n1).n2.n3.fltVal,0));
    FUN_00804988(param_1,unaff_EBX);
    break;
  case 5:
    puStackY_30 = (undefined4 *)0x812fc1;
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_0080a10c((int *)((int)register0x00000010 + -0x14),uVar5,0,
                 SUB101((float10)(param_2->n1).n2.n3.llVal,0));
    FUN_00804988(param_1,unaff_ESI);
    break;
  case 6:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00812bb0(&local_18);
    FUN_00804bbc(param_1,local_18);
    break;
  case 7:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00812be8(&local_1c);
    FUN_00804bbc(param_1,local_1c);
    break;
  case 8:
    puVar7 = &local_20;
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00805150((BSTR)((int)register0x00000010 + -0x24),(param_2->n1).n2.n3.bstrVal);
    FUN_0080523c((int)puVar7,1,0x7fffffff,(BSTR)puVar7);
    FUN_00804bbc(param_1,local_20);
    break;
  case 9:
  case 0xd:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00812ce4((undefined2 *)param_2,(int *)&local_40);
    FUN_00804988(param_1,local_40);
    break;
  default:
    if (uVar1 == 0x100) {
      local_18 = (LPCWSTR)((int)register0x00000010 + -4);
      FUN_00804988(param_1,(param_2->n1).n2.n3.punkVal);
    }
    else {
      uVar5 = (uint)(ushort)(uVar1 - 0x101);
      if ((ushort)(uVar1 - 0x101) == 0) {
        local_18 = (LPCWSTR)((int)register0x00000010 + -4);
        FUN_00812db0(param_2,&local_44);
        FUN_00804988(param_1,local_44);
      }
      else if ((uVar1 & 0x4000) == 0) {
        local_18 = (LPCWSTR)((int)register0x00000010 + -4);
        piVar4 = FUN_00804934(param_1);
        uVar5 = FUN_00812e14((undefined2 *)param_2,piVar4);
        if ((char)uVar5 == '\0') {
          FUN_00812ce4((undefined2 *)param_2,(int *)&local_7c);
          FUN_00804988(param_1,local_7c);
        }
      }
      else {
        switch(uVar1 & 0xbfff) {
        default:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00812ce4((undefined2 *)param_2,(int *)&local_78);
          FUN_00804988(param_1,local_78);
          break;
        case 2:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00808c08((int)*(param_2->n1).n2.n3.bstrVal,(int *)&local_48);
          FUN_00804988(param_1,local_48);
          break;
        case 3:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00808c08(*(param_2->n1).n2.n3.pulVal,(int *)&local_4c);
          FUN_00804988(param_1,local_4c);
          break;
        case 4:
          puStackY_30 = (undefined4 *)0x813206;
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_0080a10c((int *)&local_50,uVar5,0,SUB101((float10)*(param_2->n1).n2.n3.pfltVal,0));
          FUN_00804988(param_1,local_50);
          break;
        case 5:
          puStackY_30 = (undefined4 *)0x813229;
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_0080a10c((int *)&local_54,uVar5,0,SUB101((float10)*(param_2->n1).n2.n3.pllVal,0));
          FUN_00804988(param_1,local_54);
          break;
        case 6:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00812bb0(&local_58);
          FUN_00804bbc(param_1,local_58);
          break;
        case 7:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00812be8(&local_5c);
          FUN_00804bbc(param_1,local_5c);
          break;
        case 8:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00804b5c(param_1,*(param_2->n1).n2.n3.pbstrVal);
          break;
        case 0xb:
          pOVar2 = (param_2->n1).n2.n3.bstrVal;
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00812c20(CONCAT22((short)((uint)pOVar2 >> 0x10),*pOVar2),(BSTR)&local_60);
          FUN_00804bbc(param_1,local_60);
          break;
        case 0xc:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00812e98(param_1,(VARIANTARG *)(param_2->n1).n2.n3.punkVal);
          break;
        case 0x10:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00808c08((int)*(param_2->n1).n2.n3.pcVal,(int *)&local_64);
          FUN_00804988(param_1,local_64);
          break;
        case 0x11:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00808c08((uint)*(param_2->n1).n2.n3.pbVal,(int *)&local_68);
          FUN_00804988(param_1,local_68);
          break;
        case 0x12:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00808c08((uint)((param_2->n1).n2.n3.parray)->cDims,(int *)&local_6c);
          FUN_00804988(param_1,local_6c);
          break;
        case 0x13:
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00808cf4((int *)&local_70,0,0,(ulonglong)*(param_2->n1).n2.n3.pulVal);
          FUN_00804988(param_1,local_70);
          break;
        case 0x14:
          pSVar3 = (param_2->n1).n2.n3.parray;
          local_18 = (LPCWSTR)((int)register0x00000010 + -4);
          FUN_00808cf4((int *)&local_74,uVar5,0,
                       CONCAT26((short)(pSVar3->cbElements >> 0x10),*(undefined6 *)pSVar3));
          FUN_00804988(param_1,local_74);
        }
      }
    }
    break;
  case 0xb:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00812c20((uint)(param_2->n1).n2.n3.uiVal,(BSTR)((int)register0x00000010 + -0x28));
    FUN_00804bbc(param_1,in_stack_ffffffd8);
    break;
  case 0xc:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00812e98(param_1,(VARIANTARG *)(param_2->n1).n2.n3.punkVal);
    break;
  case 0x10:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00808c08((int)(param_2->n1).n2.n3.cVal,(int *)((int)register0x00000010 + -0x2c));
    FUN_00804988(param_1,in_stack_ffffffd4);
    break;
  case 0x11:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00808c08((uint)(param_2->n1).n2.n3.bVal,(int *)&puStackY_30);
    FUN_00804988(param_1,puStackY_30);
    break;
  case 0x12:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00808c08((uint)(param_2->n1).n2.n3.uiVal,(int *)&local_34);
    FUN_00804988(param_1,local_34);
    break;
  case 0x13:
    local_18 = (LPCWSTR)((int)register0x00000010 + -4);
    FUN_00808cf4((int *)&local_38,0,0,(ulonglong)(param_2->n1).n2.n3.ulVal);
    FUN_00804988(param_1,local_38);
    break;
  case 0x14:
    FUN_00808cf4((int *)&local_3c,uVar5,0,
                 CONCAT26((short)((uint)(param_2->n1).n2.n3.brecVal.pRecInfo >> 0x10),
                          *(undefined6 *)&(param_2->n1).n2.n3.llVal));
    FUN_00804988(param_1,local_3c);
  }
  *in_FS_OFFSET = local_20;
  local_18 = 
  L"孞\xe58b썝譕菬\xecc4噓줳䶉诬诲㏘嗀虨脴搀ヿ襤贠\xf045\xe850내\xffff쀳桕㑩\x81､搰₉ࡪjh\x04匀䖍僰鲡谿謀＀曐ᎋ륦\b꟨ￃ囿䖍诬\xf855࿨＝诿\xec45ﾹ\xffff멿\x01"
  ;
  local_1c = L"䖍몤\x03";
  FUN_00804958((int *)&local_7c,7);
  local_1c = L"䖍몰\v";
  FUN_00805058(&local_60,3);
  local_1c = L"䖍뫜\x05";
  FUN_00804958((int *)&local_54,0xb);
  local_1c = L"䖍뫰\x04";
  FUN_00805058((undefined4 *)((int)register0x00000010 + -0x28),5);
  local_1c = 
  L"\xe9c3ང\xffff럫孞\xe58b썝譕菬\xecc4噓줳䶉诬诲㏘嗀虨脴搀ヿ襤贠\xf045\xe850내\xffff쀳桕㑩\x81､搰₉ࡪjh\x04匀䖍僰鲡谿謀＀曐ᎋ륦\b꟨ￃ囿䖍诬\xf855࿨＝诿\xec45ﾹ\xffff멿\x01"
  ;
  FUN_00804958((int *)((int)register0x00000010 + -0x14),4);
  return;
}

