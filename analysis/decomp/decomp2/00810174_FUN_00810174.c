// 00810174 FUN_00810174 size=469

void FUN_00810174(VARIANTARG *param_1,VARIANTARG *param_2,VARIANTARG *param_3)

{
  ushort uVar1;
  undefined2 uVar3;
  uint uVar2;
  VARIANTARG *extraout_ECX;
  VARIANTARG *extraout_ECX_00;
  VARIANTARG *extraout_ECX_01;
  VARIANTARG *extraout_ECX_02;
  VARIANTARG *extraout_ECX_03;
  VARIANTARG *extraout_ECX_04;
  VARIANTARG *extraout_ECX_05;
  VARIANTARG *extraout_ECX_06;
  VARIANTARG *extraout_ECX_07;
  VARIANTARG *extraout_ECX_08;
  VARIANTARG *extraout_ECX_09;
  VARIANTARG *extraout_ECX_10;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  float10 in_ST0;
  
  uVar1 = (param_2->n1).n2.vt;
  uVar3 = (undefined2)((uint)param_1 >> 0x10);
  if (param_3 == (VARIANTARG *)(uint)uVar1) {
    FUN_0080fea8(param_1,param_2,param_3);
    return;
  }
  if (uVar1 == 0x400c) {
    FUN_00810174(param_1,(VARIANTARG *)(param_2->n1).n2.n3.punkVal,param_3);
  }
  else {
    switch(param_3) {
    case (VARIANTARG *)0x0:
      if (((param_2->n1).n2.vt == 1) && (DAT_008c2350 != '\0')) {
        FUN_0080f348(CONCAT22(uVar3,1),0);
      }
      else {
        FUN_0080fb80(param_1,param_3,param_3);
      }
      break;
    case (VARIANTARG *)0x1:
      FUN_0080f8e8(param_1,param_3,param_3);
      break;
    case (VARIANTARG *)0x2:
      uVar2 = FUN_00810ae0(param_2,param_3);
      FUN_00813dec(param_1,uVar2,extraout_ECX);
      break;
    case (VARIANTARG *)0x3:
      uVar2 = FUN_00810538(param_2);
      FUN_00813d4c(param_1,uVar2,extraout_ECX_00);
      break;
    case (VARIANTARG *)0x4:
      FUN_00811ea4(param_2,param_3);
      FUN_00813e38(param_1,extraout_EDX,extraout_ECX_01,(LONG)(float)in_ST0);
      break;
    case (VARIANTARG *)0x5:
      FUN_00811b0c(param_2);
      FUN_00813e5c(param_1,extraout_EDX_00,extraout_ECX_02,SUB84((double)in_ST0,0),
                   (IRecordInfo *)((ulonglong)(double)in_ST0 >> 0x20));
      break;
    case (VARIANTARG *)0x6:
      FUN_008127e4(param_2,param_3,param_3);
      FUN_00813e88(param_1,extraout_EDX_01,extraout_ECX_03,(LONG)(longlong)ROUND(in_ST0),
                   (IRecordInfo *)((ulonglong)(longlong)ROUND(in_ST0) >> 0x20));
      break;
    case (VARIANTARG *)0x7:
      FUN_0081227c(param_2,param_3,param_3);
      FUN_00813eb4(param_1,extraout_EDX_02,extraout_ECX_04,SUB84((double)in_ST0,0),
                   (IRecordInfo *)((ulonglong)(double)in_ST0 >> 0x20));
      break;
    case (VARIANTARG *)0x8:
      FUN_0080ff58(param_1,param_2);
      break;
    case (VARIANTARG *)0x9:
      FUN_0080fff0(param_1,(short *)param_2,(int *)param_3);
      break;
    default:
      if (param_3 == (VARIANTARG *)0x100) {
        FUN_0080ffa4(param_1,param_2);
      }
      else if (param_3 == (VARIANTARG *)0x101) {
        FUN_0080f348(CONCAT22(uVar3,uVar1),0x101);
      }
      else {
        FUN_00810108(param_1,param_2,(int *)param_3);
      }
      break;
    case (VARIANTARG *)0xb:
      uVar2 = FUN_008115f8(param_2,param_3,(uint)param_3);
      FUN_00813ee0(param_1,uVar2,extraout_ECX_05);
      break;
    case (VARIANTARG *)0xd:
      FUN_0081003c(param_1,param_2,(int *)param_3);
      break;
    case (VARIANTARG *)0x10:
      uVar2 = FUN_00810988(param_2,param_3);
      FUN_00813dcc(param_1,uVar2,extraout_ECX_06);
      break;
    case (VARIANTARG *)0x11:
      uVar2 = FUN_00810a38(param_2,param_3);
      FUN_00813d6c(param_1,uVar2,extraout_ECX_07);
      break;
    case (VARIANTARG *)0x12:
      uVar2 = FUN_00810bd8(param_2,param_3);
      FUN_00813d8c(param_1,uVar2,extraout_ECX_08);
      break;
    case (VARIANTARG *)0x13:
      uVar2 = FUN_00810cb0(param_2,param_3);
      FUN_00813dac(param_1,uVar2,extraout_ECX_09);
      break;
    case (VARIANTARG *)0x14:
      uVar2 = FUN_00810ffc(param_2);
      FUN_00813e0c(param_1,extraout_EDX_03,extraout_ECX_10,uVar2,(IRecordInfo *)extraout_EDX_03);
    }
  }
  return;
}

