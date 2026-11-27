// 0081f2e8 FUN_0081f2e8 size=422

void FUN_0081f2e8(int param_1,VARIANTARG *param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  uint extraout_ECX;
  uint extraout_ECX_00;
  VARIANTARG *extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  VARIANTARG *extraout_ECX_05;
  VARIANTARG *extraout_ECX_06;
  VARIANTARG *extraout_ECX_07;
  VARIANTARG *extraout_ECX_08;
  VARIANTARG *extraout_ECX_09;
  VARIANTARG *extraout_ECX_10;
  VARIANTARG *extraout_ECX_11;
  VARIANTARG *extraout_ECX_12;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 *in_FS_OFFSET;
  VARIANTARG *pVVar4;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  VARIANTARG *pVStack_28;
  undefined1 local_20 [16];
  BSTR local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  pVStack_28 = (VARIANTARG *)(local_20 + 0x1c);
  pVVar4 = (VARIANTARG *)(local_20 + 0x1c);
  local_c = (undefined4 *)0x0;
  local_10 = (BSTR)0x0;
  local_20._12_4_ = 0;
  local_20._8_4_ = 0;
  local_20._4_4_ = 0;
  local_20._0_4_ = 0;
  puStack_2c = &LAB_0081f4e2;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_1;
  FUN_0080fb80(param_2,param_2,(VARIANTARG *)0x0);
  uVar1 = FUN_0081d170(local_8,extraout_EDX,extraout_ECX);
  switch(uVar1 & 0x7f) {
  case 0:
  case 0xd:
    uVar1 = FUN_0081ebd0(local_8,extraout_EDX_00,extraout_ECX_00);
    if ((char)uVar1 != '\r') {
      FUN_00815234(param_2,extraout_EDX_01,extraout_ECX_01);
    }
    break;
  default:
    piVar3 = FUN_0080c468((int *)PTR_DAT_00816608,'\x01',(undefined4 *)PTR_PTR_008c401c);
    FUN_00804350((int)piVar3);
    break;
  case 2:
    iVar2 = FUN_0081dce0(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813d10(param_2,(int)(char)iVar2,
                 (VARIANTARG *)CONCAT31((int3)((uint)extraout_ECX_02 >> 8),0xff));
    break;
  case 3:
    iVar2 = FUN_0081dce0(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813d10(param_2,(int)(short)iVar2,
                 (VARIANTARG *)CONCAT31((int3)((uint)extraout_ECX_03 >> 8),0xfe));
    break;
  case 4:
    iVar2 = FUN_0081dce0(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813d10(param_2,iVar2,(VARIANTARG *)CONCAT31((int3)((uint)extraout_ECX_04 >> 8),0xfc));
    break;
  case 5:
    FUN_0081dac4(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813f08(param_2,extraout_EDX_02,extraout_ECX_05);
    break;
  case 6:
  case 0xc:
    FUN_0081ea30(local_8,(int *)&local_c);
    FUN_00813f44(param_2,local_c,extraout_ECX_09);
    break;
  case 8:
  case 9:
    uVar1 = FUN_0081ebd0(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813ee0(param_2,CONCAT31((int3)((uint)extraout_EDX_06 >> 8),(char)uVar1 == '\t'),
                 extraout_ECX_11);
    break;
  case 10:
    FUN_0081f120((undefined2 *)local_20,extraout_EDX_00,extraout_ECX_00,(int)(local_20 + 0x1c));
    FUN_0080fea8(param_2,(VARIANTARG *)local_20,pVVar4);
    break;
  case 0xf:
    FUN_0081db08(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813f08(param_2,extraout_EDX_03,extraout_ECX_06);
    break;
  case 0x10:
    FUN_0081db4c(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813f30(param_2,extraout_EDX_04,extraout_ECX_07);
    break;
  case 0x11:
    FUN_0081db9c(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813f1c(param_2,extraout_EDX_05,extraout_ECX_08);
    break;
  case 0x12:
  case 0x14:
    FUN_0081eaec(local_8,&local_10,extraout_ECX_00);
    FUN_00813f70(param_2,(int)local_10,extraout_ECX_10);
    break;
  case 0x13:
    iVar2 = FUN_0081dd4c(local_8,extraout_EDX_00,extraout_ECX_00);
    FUN_00813e0c(param_2,extraout_EDX_07,extraout_ECX_12,iVar2,(IRecordInfo *)extraout_EDX_07);
  }
  pVVar4 = pVStack_28;
  *in_FS_OFFSET = uStack_30;
  pVStack_28 = (VARIANTARG *)&LAB_0081f4e9;
  puStack_2c = (undefined1 *)0x81f4d1;
  FUN_0080fb94((VARIANTARG *)local_20,uStack_30,pVVar4);
  puStack_2c = (undefined1 *)0x81f4d9;
  FUN_00805040(&local_10);
  puStack_2c = (undefined1 *)0x81f4e1;
  FUN_00804934((int *)&local_c);
  return;
}

