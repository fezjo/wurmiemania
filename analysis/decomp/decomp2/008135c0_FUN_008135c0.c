// 008135c0 FUN_008135c0 size=1194

void FUN_008135c0(BSTR *param_1,VARIANTARG *param_2)

{
  ushort uVar1;
  SAFEARRAY *pSVar2;
  char cVar3;
  uint uVar4;
  BSTR pOVar5;
  LPCSTR unaff_EBX;
  OLECHAR *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  OLECHAR *local_78;
  OLECHAR *local_74;
  LPCSTR local_70;
  LPCSTR local_6c;
  LPCSTR local_68;
  LPCSTR local_64;
  LPCSTR local_60;
  OLECHAR *local_5c;
  OLECHAR *local_58;
  OLECHAR *local_54;
  LPCSTR local_50;
  LPCSTR local_4c;
  LPCSTR local_48;
  LPCSTR local_44;
  OLECHAR *local_40;
  OLECHAR *local_3c;
  LPCSTR local_38;
  LPCSTR pCStackY_34;
  LPCSTR in_stack_ffffffd0;
  LPCSTR in_stack_ffffffd4;
  undefined2 uVar6;
  undefined2 uVar7;
  OLECHAR *local_24;
  undefined1 *local_20;
  OLECHAR *local_1c;
  LPCSTR local_10;
  LPCSTR local_c;
  undefined4 local_8;
  
  local_1c = (OLECHAR *)((int)register0x00000010 + -4);
  local_10 = (LPCSTR)0xe;
  do {
    local_8 = (LPCSTR)0x0;
    local_10 = local_10 + -1;
  } while (local_10 != (LPCSTR)0x0);
  local_20 = &LAB_00813b12;
  local_24 = (OLECHAR *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  uVar1 = (param_2->n1).n2.vt;
  uVar4 = (uint)uVar1;
  switch(uVar4) {
  case 0:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00805040(param_1);
    break;
  case 1:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    if (DAT_008c2350 != '\0') {
      local_1c = (OLECHAR *)((int)register0x00000010 + -4);
      FUN_0080f348(1,8);
    }
    FUN_0080518c((BSTR)param_1,DAT_008c2354);
    break;
  case 2:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00808c08((int)(param_2->n1).n2.n3.iVal,&local_8);
    FUN_0080518c((BSTR)param_1,local_8);
    break;
  case 3:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00808c08((param_2->n1).n2.n3.ulVal,(int *)&local_c);
    FUN_0080518c((BSTR)param_1,local_c);
    break;
  case 4:
    pCStackY_34 = (LPCSTR)0x8136c9;
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_0080a10c((int *)&local_10,uVar4,0,SUB101((float10)(param_2->n1).n2.n3.fltVal,0));
    FUN_0080518c((BSTR)param_1,local_10);
    break;
  case 5:
    pCStackY_34 = (LPCSTR)0x8136ea;
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_0080a10c((int *)((int)register0x00000010 + -0x14),uVar4,0,
                 SUB101((float10)(param_2->n1).n2.n3.llVal,0));
    FUN_0080518c((BSTR)param_1,unaff_EBX);
    break;
  case 6:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00812bb0((undefined4 *)((int)register0x00000010 + -0x18));
    FUN_0080507c(param_1,unaff_ESI);
    break;
  case 7:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00812be8(&local_1c);
    FUN_0080507c(param_1,local_1c);
    break;
  case 8:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00805150((BSTR)&local_20,(param_2->n1).n2.n3.bstrVal);
    FUN_0080523c((int)local_20,1,0x7fffffff,(BSTR)param_1);
    break;
  case 9:
  case 0xd:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_008133dc((undefined2 *)param_2,(BSTR)&local_3c);
    FUN_0080507c(param_1,local_3c);
    break;
  default:
    if (uVar1 == 0x100) {
      local_1c = (OLECHAR *)((int)register0x00000010 + -4);
      FUN_0080518c((BSTR)param_1,(LPCSTR)(param_2->n1).n2.n3.bstrVal);
    }
    else {
      uVar4 = (uint)(ushort)(uVar1 - 0x101);
      if ((ushort)(uVar1 - 0x101) == 0) {
        local_1c = (OLECHAR *)((int)register0x00000010 + -4);
        FUN_00813494(param_2,&local_40);
        FUN_0080507c(param_1,local_40);
      }
      else if ((uVar1 & 0x4000) == 0) {
        local_1c = (OLECHAR *)((int)register0x00000010 + -4);
        pOVar5 = (BSTR)FUN_00805040(param_1);
        cVar3 = FUN_008134f8((ushort *)param_2,pOVar5);
        if (cVar3 == '\0') {
          FUN_008133dc((undefined2 *)param_2,(BSTR)&local_78);
          FUN_0080507c(param_1,local_78);
        }
      }
      else {
        switch(uVar1 & 0xbfff) {
        default:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_008133dc((undefined2 *)param_2,(BSTR)&local_74);
          FUN_0080507c(param_1,local_74);
          break;
        case 2:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00808c08((int)*(param_2->n1).n2.n3.bstrVal,(int *)&local_44);
          FUN_0080518c((BSTR)param_1,local_44);
          break;
        case 3:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00808c08(*(param_2->n1).n2.n3.pulVal,(int *)&local_48);
          FUN_0080518c((BSTR)param_1,local_48);
          break;
        case 4:
          pCStackY_34 = (LPCSTR)0x813922;
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_0080a10c((int *)&local_4c,uVar4,0,SUB101((float10)*(param_2->n1).n2.n3.pfltVal,0));
          FUN_0080518c((BSTR)param_1,local_4c);
          break;
        case 5:
          pCStackY_34 = (LPCSTR)0x813945;
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_0080a10c((int *)&local_50,uVar4,0,SUB101((float10)*(param_2->n1).n2.n3.pllVal,0));
          FUN_0080518c((BSTR)param_1,local_50);
          break;
        case 6:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00812bb0(&local_54);
          FUN_0080507c(param_1,local_54);
          break;
        case 7:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00812be8(&local_58);
          FUN_0080507c(param_1,local_58);
          break;
        case 8:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00805150((BSTR)param_1,*(param_2->n1).n2.n3.pbstrVal);
          break;
        case 0xb:
          pOVar5 = (param_2->n1).n2.n3.bstrVal;
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00812c20(CONCAT22((short)((uint)pOVar5 >> 0x10),*pOVar5),(BSTR)&local_5c);
          FUN_0080507c(param_1,local_5c);
          break;
        case 0xc:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_008135c0(param_1,(VARIANTARG *)(param_2->n1).n2.n3.punkVal);
          break;
        case 0x10:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00808c08((int)*(param_2->n1).n2.n3.pcVal,(int *)&local_60);
          FUN_0080518c((BSTR)param_1,local_60);
          break;
        case 0x11:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00808c08((uint)*(param_2->n1).n2.n3.pbVal,(int *)&local_64);
          FUN_0080518c((BSTR)param_1,local_64);
          break;
        case 0x12:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00808c08((uint)((param_2->n1).n2.n3.parray)->cDims,(int *)&local_68);
          FUN_0080518c((BSTR)param_1,local_68);
          break;
        case 0x13:
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00808cf4((int *)&local_6c,0,0,(ulonglong)*(param_2->n1).n2.n3.pulVal);
          FUN_0080518c((BSTR)param_1,local_6c);
          break;
        case 0x14:
          pSVar2 = (param_2->n1).n2.n3.parray;
          local_1c = (OLECHAR *)((int)register0x00000010 + -4);
          FUN_00808cf4((int *)&local_70,uVar4,0,
                       CONCAT26((short)(pSVar2->cbElements >> 0x10),*(undefined6 *)pSVar2));
          FUN_0080518c((BSTR)param_1,local_70);
        }
      }
    }
    break;
  case 0xb:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00812c20((uint)(param_2->n1).n2.n3.uiVal,(BSTR)&local_24);
    FUN_0080507c(param_1,local_24);
    break;
  case 0xc:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_008135c0(param_1,(VARIANTARG *)(param_2->n1).n2.n3.punkVal);
    break;
  case 0x10:
    uVar6 = 0x377d;
    uVar7 = 0x81;
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00808c08((int)(param_2->n1).n2.n3.cVal,(int *)((int)register0x00000010 + -0x28));
    FUN_0080518c((BSTR)param_1,(LPCSTR)CONCAT22(uVar7,uVar6));
    break;
  case 0x11:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00808c08((uint)(param_2->n1).n2.n3.bVal,(int *)((int)register0x00000010 + -0x2c));
    FUN_0080518c((BSTR)param_1,in_stack_ffffffd4);
    break;
  case 0x12:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00808c08((uint)(param_2->n1).n2.n3.uiVal,(int *)((int)register0x00000010 + -0x30));
    FUN_0080518c((BSTR)param_1,in_stack_ffffffd0);
    break;
  case 0x13:
    local_1c = (OLECHAR *)((int)register0x00000010 + -4);
    FUN_00808cf4((int *)&pCStackY_34,0,0,(ulonglong)(param_2->n1).n2.n3.ulVal);
    FUN_0080518c((BSTR)param_1,pCStackY_34);
    break;
  case 0x14:
    FUN_00808cf4((int *)&local_38,uVar4,0,
                 CONCAT26((short)((uint)(param_2->n1).n2.n3.brecVal.pRecInfo >> 0x10),
                          *(undefined6 *)&(param_2->n1).n2.n3.llVal));
    FUN_0080518c((BSTR)param_1,local_38);
  }
  *in_FS_OFFSET = local_24;
  local_1c = (OLECHAR *)&LAB_00813b19;
  local_20 = (undefined1 *)0x813ab6;
  FUN_00805058(&local_78,2);
  local_20 = (undefined1 *)0x813ac3;
  FUN_00804958((int *)&local_70,5);
  local_20 = (undefined1 *)0x813ad0;
  FUN_00805058(&local_5c,3);
  local_20 = (undefined1 *)0x813add;
  FUN_00804958((int *)&local_50,4);
  local_20 = (undefined1 *)0x813aea;
  FUN_00805058(&local_40,2);
  local_20 = (undefined1 *)0x813af7;
  FUN_00804958((int *)&local_38,5);
  local_20 = (undefined1 *)0x813b04;
  FUN_00805058(&local_24,4);
  local_20 = (undefined1 *)0x813b11;
  FUN_00804958((int *)((int)register0x00000010 + -0x14),4);
  return;
}

