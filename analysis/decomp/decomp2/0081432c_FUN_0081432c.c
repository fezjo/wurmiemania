// 0081432c FUN_0081432c size=350

uint FUN_0081432c(VARIANTARG *param_1,VARIANTARG *param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  uint uVar4;
  undefined3 extraout_var;
  uint uVar5;
  undefined4 uVar6;
  undefined *puVar7;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  uint extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  float10 in_ST0;
  float10 in_ST1;
  double dVar8;
  longlong lVar9;
  
  uVar4 = FUN_00814000(CONCAT22((short)((uint)param_1 >> 0x10),(param_1->n1).n2.vt));
  bVar1 = (&DAT_008c2360)[uVar4 & 0xffff];
  uVar4 = FUN_00814000((uint)(param_2->n1).n2.vt);
  bVar2 = (&DAT_008c2360)[uVar4 & 0xffff];
  puVar7 = &DAT_008c239c + (uint)bVar1 * 0xb;
  uVar4 = (uint)(byte)puVar7[bVar2];
  switch(uVar4) {
  case 0:
    uVar6 = FUN_0080f3e4();
    uVar4 = CONCAT31((int3)((uint)uVar6 >> 8),1);
    break;
  case 1:
    uVar4 = FUN_008140f8(bVar1,bVar2);
    break;
  case 2:
    uVar3 = FUN_0081410c(bVar1,bVar2,param_3);
    uVar4 = CONCAT31(extraout_var,uVar3);
    break;
  case 3:
    uVar4 = FUN_00810538(param_2);
    uVar5 = FUN_00810538(param_1);
    uVar4 = FUN_008141f4(uVar5,uVar4);
    break;
  case 4:
    FUN_00811b0c(param_1);
    dVar8 = (double)in_ST0;
    uVar6 = FUN_00811b0c(param_2);
    uVar4 = FUN_00814244(uVar6,extraout_EDX,extraout_ECX,(double)in_ST1,dVar8);
    break;
  case 5:
    FUN_008127e4(param_1,uVar4,puVar7);
    lVar9 = (longlong)ROUND(in_ST0);
    uVar6 = FUN_008127e4(param_2,extraout_EDX_02,extraout_ECX_02);
    uVar4 = FUN_00814294(uVar6,extraout_EDX_03,extraout_ECX_03,(longlong)ROUND(in_ST1),lVar9);
    break;
  case 6:
    uVar4 = FUN_008142c0(param_1,param_2);
    break;
  case 7:
    uVar4 = FUN_008115f8(param_2,uVar4,(uint)puVar7);
    uVar4 = uVar4 & 0x7f;
    uVar5 = FUN_008115f8(param_1,extraout_EDX_04,extraout_ECX_04);
    uVar4 = FUN_008141f4(uVar5 & 0x7f,uVar4);
    break;
  case 8:
    FUN_0081227c(param_1,uVar4,puVar7);
    dVar8 = (double)in_ST0;
    uVar6 = FUN_0081227c(param_2,extraout_EDX_00,extraout_ECX_00);
    uVar4 = FUN_0081426c(uVar6,extraout_EDX_01,extraout_ECX_01,(double)in_ST1,dVar8);
    break;
  case 9:
    FUN_00810ffc(param_1);
    FUN_00810ffc(param_2);
    uVar4 = FUN_00814208();
    break;
  case 10:
    uVar4 = FUN_00814024(param_1,param_2,param_3);
    break;
  default:
    uVar6 = FUN_0080f3e4();
    uVar4 = CONCAT31((int3)((uint)uVar6 >> 8),1);
  }
  return uVar4;
}

