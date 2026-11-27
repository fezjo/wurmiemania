// 008211f8 FUN_008211f8 size=830

void FUN_008211f8(int param_1,VARIANTARG *param_2)

{
  char cVar1;
  bool bVar2;
  ushort uVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  uint extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  int *extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStackY_17c;
  undefined1 *puStackY_178;
  undefined4 uStack_170;
  undefined1 *puStack_16c;
  undefined4 uStack_168;
  undefined4 uVar8;
  undefined4 uStack_158;
  undefined1 *puStack_154;
  undefined1 *puStack_150;
  byte local_140 [256];
  uint *local_40;
  uint *local_3c;
  undefined4 *local_38;
  uint *local_34;
  BSTR local_30;
  uint local_2c;
  int *local_20;
  uint local_1c;
  int *local_18;
  undefined4 *local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_150 = local_140 + 0x13c;
  local_40 = (uint *)0x0;
  local_3c = (uint *)0x0;
  local_38 = (undefined4 *)0x0;
  local_34 = (uint *)0x0;
  local_30 = (LPCWSTR)0x0;
  local_20 = (int *)0x0;
  puStack_154 = &LAB_008215d4;
  uStack_158 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_158;
  local_8 = param_1;
  cVar1 = FUN_00814d9c((short *)param_2);
  if (cVar1 != '\0') {
    piVar4 = FUN_0080c468((int *)PTR_DAT_00816660,'\x01',(undefined4 *)PTR_PTR_008c3e00);
    FUN_00804350((int)piVar4);
  }
  uVar3 = FUN_00814c34((undefined2 *)param_2);
  uVar5 = (uint)(uVar3 & 0xfff);
  if (uVar5 < 8) {
    if (uVar5 == 7) {
      FUN_00811e88(param_2);
      FUN_0081fe10(local_8,extraout_EDX_03,extraout_ECX_04,SUB84((double)in_ST0,0));
      goto LAB_00821599;
    }
    switch(uVar5) {
    case 0:
      FUN_00821840(local_8,0xd,extraout_ECX);
      break;
    case 1:
      FUN_00821840(local_8,0,extraout_ECX);
      break;
    case 2:
    case 3:
switchD_0082126f_caseD_2:
      uVar5 = FUN_00810538(param_2);
      FUN_0081fef8(local_8,uVar5,extraout_ECX_00);
      break;
    case 4:
      FUN_00811e88(param_2);
      FUN_0081fdc8(local_8,extraout_EDX_00,extraout_ECX_01,(float)in_ST0);
      break;
    case 5:
      FUN_00811e88(param_2);
      uStack_168 = (byte *)0x821360;
      FUN_0081fda4(local_8,extraout_EDX_01,extraout_ECX_02,SUB104(in_ST0,0));
      break;
    case 6:
      FUN_008127e4(param_2,extraout_EDX,extraout_ECX);
      FUN_0081fdec(local_8,extraout_EDX_02,extraout_ECX_03,(int)(longlong)ROUND(in_ST0));
      break;
    default:
      goto switchD_0082126f_default;
    }
  }
  else {
    if (uVar5 < 0x10) {
      if (uVar5 == 8) {
        FUN_008135c0(&local_30,param_2);
        FUN_0082178c(local_8,local_30);
        goto LAB_00821599;
      }
      if (uVar5 == 0xb) {
        bVar2 = FUN_00811940(param_2,extraout_EDX,extraout_ECX);
        if (bVar2) {
          FUN_00821840(local_8,9,extraout_ECX_05);
        }
        else {
          FUN_00821840(local_8,8,extraout_ECX_05);
        }
        goto LAB_00821599;
      }
    }
    else {
      if (uVar5 - 0x10 < 3) goto switchD_0082126f_caseD_2;
      if (uVar5 - 0x13 < 2) {
        local_2c = FUN_00810ffc(param_2);
        FUN_0081ff6c(local_8,extraout_EDX_04,extraout_ECX_06,local_2c,extraout_EDX_04);
        goto LAB_00821599;
      }
      if (uVar5 == 0x100) {
        FUN_00812e98((int *)&local_34,param_2);
        FUN_00821738(local_8,local_34);
        goto LAB_00821599;
      }
    }
switchD_0082126f_default:
    uVar8 = *in_FS_OFFSET;
    *in_FS_OFFSET = local_140 + -0x24;
    uStack_168 = (byte *)0x8213fd;
    iVar6 = FUN_00815094((uint)(param_2->n1).n2.vt,&local_c);
    if ((char)iVar6 != '\0') {
      uStack_168 = (byte *)0x821409;
      uStack_168 = (byte *)FUN_008062d4((int *)&local_20);
      puStack_16c = (undefined1 *)0x821414;
      FUN_00813b98((int *)&local_38,param_2,extraout_ECX_07);
      uStack_168 = (byte *)0x821422;
      uVar7 = FUN_0080dea8(local_38);
      if ((char)uVar7 != '\0') {
        local_14 = (undefined4 *)0x0;
        uStack_168 = (byte *)0x821451;
        local_10 = FUN_00803b54((int *)PTR_PTR_00817348,'\x01',extraout_ECX_08);
        puStack_16c = &LAB_00821567;
        uStack_170 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_170;
        uStack_168 = local_140 + 0x13c;
        local_14 = (undefined4 *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',extraout_ECX_09);
        puStackY_178 = (undefined1 *)0x821485;
        local_18 = FUN_0081c5b4((int *)PTR_PTR_008177b0,'\x01',local_10,0x400);
        puStackY_178 = &LAB_0082150d;
        uStackY_17c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStackY_17c;
        (**(code **)(*local_20 + 0x10))(local_20,param_2,local_14);
        local_1c = (**(code **)*local_14)();
        FUN_00803ad4(*local_c,local_140);
        FUN_00804b98((int *)&local_40,local_140);
        FUN_00821738((int)local_18,local_40);
        FUN_0081f5e8((int)local_18,&local_1c,4);
        FUN_0081f5e8((int)local_18,(undefined4 *)local_14[1],local_1c);
        *in_FS_OFFSET = uStackY_17c;
        puStackY_178 = (undefined1 *)0x82150c;
        FUN_00803b84(local_18);
        return;
      }
    }
    uStack_168 = (byte *)0x821430;
    FUN_00812e98((int *)&local_3c,param_2);
    uStack_168 = (byte *)0x82143b;
    FUN_00821738(local_8,local_3c);
    *in_FS_OFFSET = uVar8;
  }
LAB_00821599:
  *in_FS_OFFSET = uStack_158;
  puStack_150 = &LAB_008215db;
  puStack_154 = (undefined1 *)0x8215b3;
  FUN_00804958((int *)&local_40,2);
  puStack_154 = (undefined1 *)0x8215bb;
  FUN_008062d4((int *)&local_38);
  puStack_154 = (undefined1 *)0x8215c3;
  FUN_00804934((int *)&local_34);
  puStack_154 = (undefined1 *)0x8215cb;
  FUN_00805040(&local_30);
  puStack_154 = (undefined1 *)0x8215d3;
  FUN_008062d4((int *)&local_20);
  return;
}

