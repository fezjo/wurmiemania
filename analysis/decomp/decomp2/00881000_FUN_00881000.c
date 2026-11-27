// 00881000 FUN_00881000 size=747

void FUN_00881000(int param_1,int param_2,undefined4 param_3,int *param_4,char param_5,
                 undefined4 param_6)

{
  int *piVar1;
  int iVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 *puVar3;
  undefined4 *puVar4;
  float *pfVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_190c [1476];
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  float local_130;
  int local_110;
  int local_10c;
  undefined4 local_108;
  float afStack_104 [6];
  undefined4 local_ec;
  float local_e8 [4];
  int local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  char local_b8;
  undefined1 local_b7;
  undefined1 local_b6;
  int local_b4;
  undefined4 local_b0;
  float afStack_ac [7];
  undefined4 local_90;
  float local_8c;
  float local_88 [24];
  undefined4 local_28;
  undefined4 auStack_24 [3];
  undefined1 local_18;
  undefined1 local_17;
  char local_16;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  bVar7 = 0;
  *(undefined4 *)(param_1 + 0x60) = 0;
  local_8 = param_3;
  FUN_00803d80(*(int **)(param_2 + 0x24),param_2,param_3);
  *(int *)(param_1 + 0x4c) = param_2;
  FUN_0080315c(&local_110,0x100,0);
  local_b7 = *(undefined1 *)(param_1 + 0x50);
  local_b6 = *(undefined1 *)(param_1 + 0x51);
  local_18 = *(undefined1 *)(param_2 + 0x10c);
  local_b8 = param_5;
  iVar2 = *(int *)(*(int *)(param_1 + 0x4c) + 0x118);
  puVar3 = (undefined4 *)(iVar2 + 0x1c + (uint)bVar7 * -8);
  local_28 = *(undefined4 *)(iVar2 + 0x18);
  puVar4 = puVar3 + (uint)bVar7 * -2 + 1;
  auStack_24[(uint)bVar7 * -2] = *puVar3;
  local_110 = param_1;
  local_10c = param_2;
  auStack_24[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] = *puVar4;
  (auStack_24 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
       puVar4[(uint)bVar7 * -2 + 1];
  iVar2 = *(int *)(param_2 + 0x130);
  pfVar5 = (float *)(param_2 + 0xf0 + (uint)bVar7 * -8);
  local_108 = *(undefined4 *)(param_2 + 0xec);
  pfVar6 = pfVar5 + (uint)bVar7 * -2 + 1;
  afStack_104[(uint)bVar7 * -2] = *pfVar5;
  afStack_104[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] = *pfVar6;
  (afStack_104 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
       pfVar6[(uint)bVar7 * -2 + 1];
  pfVar5 = (float *)(iVar2 + 0xac + (uint)bVar7 * -8);
  afStack_104[3] = *(float *)(iVar2 + 0xa8);
  pfVar6 = pfVar5 + (uint)bVar7 * -2 + 1;
  afStack_104[(uint)bVar7 * -2 + 4] = *pfVar5;
  afStack_104[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 5] = *pfVar6;
  (afStack_104 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 5)[(uint)bVar7 * -2 + 1] =
       pfVar6[(uint)bVar7 * -2 + 1];
  FUN_008603ac(afStack_104 + 3);
  local_ec = 0;
  FUN_0085fe7c(afStack_104 + 3,(float *)(*(int *)(iVar2 + 0x4c) + 0x18),(float *)&stack0xfffffee0);
  FUN_0085fe7c((float *)&stack0xfffffee0,afStack_104 + 3,&stack0xfffffed0);
  local_e8[0] = local_130;
  afStack_104[(uint)bVar7 * -2 + 8] = afStack_104[(uint)bVar7 * -2 + -10];
  afStack_104[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 9] =
       afStack_104[(uint)bVar7 * -2 + (uint)bVar7 * -2 + -9];
  (afStack_104 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 9)[(uint)bVar7 * -2 + 1] =
       (afStack_104 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + -9)[(uint)bVar7 * -2 + 1];
  FUN_008603ac(afStack_104 + 7);
  local_b0 = local_108;
  afStack_ac[(uint)bVar7 * -2] = afStack_104[(uint)bVar7 * -2];
  afStack_ac[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
       afStack_104[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
  (afStack_ac + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
       (afStack_104 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
  afStack_ac[3] = afStack_104[3];
  afStack_ac[(uint)bVar7 * -2 + 4] = afStack_104[(uint)bVar7 * -2 + 4];
  afStack_ac[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 5] =
       afStack_104[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 5];
  (afStack_ac + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 5)[(uint)bVar7 * -2 + 1] =
       (afStack_104 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 5)[(uint)bVar7 * -2 + 1];
  local_90 = *(undefined4 *)(iVar2 + 0xa0);
  local_8c = *(float *)(iVar2 + 0x98) + *(float *)(iVar2 + 0x94);
  FUN_00880fc8((float *)&stack0xfffffe30);
  FUN_00861a70((float *)&stack0xfffffe30,(float *)&stack0xfffffe70);
  pfVar5 = (float *)&stack0xfffffe70;
  pfVar6 = afStack_ac + 9;
  for (iVar2 = 0x18; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar6 = *pfVar5;
    pfVar5 = pfVar5 + (uint)bVar7 * -2 + 1;
    pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
  }
  local_d4 = local_8;
  local_d0 = param_6;
  local_cc = *(undefined4 *)(param_2 + 0x124);
  local_d8 = param_2 + 0x68;
  local_b4 = *(int *)(param_2 + 0x18);
  FUN_0086ee78(local_b4);
  local_17 = 0;
  if (((*(byte *)(param_2 + 0x11f) & 0x40) == 0) && (local_b8 != '\x01')) {
    local_16 = '\0';
  }
  else {
    local_16 = '\x01';
  }
  if (local_16 == '\0') {
    uVar12 = 0xffffffff;
    uVar11 = 0xffffffff;
    uVar10 = 0xffffffff;
    uVar9 = 0xffffffff;
    glColorMask();
  }
  else {
    uVar12 = 0;
    uVar11 = 0;
    uVar10 = 0;
    uVar9 = 0;
    glColorMask();
  }
  if (*(short *)(param_2 + 0x1a2) != 0) {
    (**(code **)(param_2 + 0x1a0))
              (*(undefined4 *)(param_2 + 0x1a4),param_2,&local_110,uVar9,uVar10,uVar11,uVar12);
  }
  if (param_4 == (int *)0x0) {
    FUN_0087e3fc(*(int **)(param_1 + 0x34),(int)&local_110);
  }
  else {
    FUN_0087e3fc(param_4,(int)&local_110);
  }
  uVar8 = 0xffffffff;
  uVar12 = 0xffffffff;
  uVar11 = 0xffffffff;
  uVar10 = 0xffffffff;
  glColorMask();
  local_10 = *(int *)(param_2 + 0x24);
  iVar2 = *(int *)(local_10 + 0xc);
  uVar9 = extraout_EDX;
  if ((0 < iVar2) && (-1 < iVar2 + -1)) {
    local_c = 0;
    do {
      piVar1 = (int *)FUN_00868d20(local_10,local_c);
      (**(code **)(*piVar1 + 0x34))(piVar1,param_2,&local_110,uVar10,uVar11,uVar12,uVar8);
      local_c = local_c + 1;
      iVar2 = iVar2 + -1;
      uVar9 = extraout_EDX_00;
    } while (iVar2 != 0);
  }
  if (*(short *)(param_2 + 0x1aa) != 0) {
    (**(code **)(param_2 + 0x1a8))(*(undefined4 *)(param_2 + 0x1ac),param_2,&local_110);
    uVar9 = extraout_EDX_01;
  }
  FUN_0086eb18(local_b4,CONCAT31((int3)((uint)uVar9 >> 8),2));
  FUN_0086eb18(local_b4,CONCAT31((int3)((uint)extraout_EDX_02 >> 8),0x13));
  FUN_0086eb18(local_b4,CONCAT31((int3)((uint)extraout_EDX_03 >> 8),0x15));
  FUN_0086eadc(local_b4,0);
  glAlphaFunc();
  return;
}

