// 00860918 FUN_00860918 size=987

void FUN_00860918(float *param_1,float *param_2,float *param_3)

{
  undefined4 uVar1;
  undefined4 uVar3;
  undefined8 uVar2;
  undefined4 uVar5;
  undefined8 uVar4;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  
  if (DAT_008c33d0 == '\x01') {
    uVar3 = (undefined4)((ulonglong)*(undefined8 *)param_1 >> 0x20);
    uVar5 = (undefined4)((ulonglong)*(undefined8 *)(param_1 + 2) >> 0x20);
    uVar1 = (undefined4)*(undefined8 *)param_1;
    uVar2 = CONCAT44(uVar1,uVar1);
    uVar1 = (undefined4)*(undefined8 *)(param_1 + 2);
    uVar4 = CONCAT44(uVar1,uVar1);
    uVar8 = PackedFloatingMUL(*(undefined8 *)param_2,uVar2);
    uVar6 = CONCAT44(uVar3,uVar3);
    uVar2 = PackedFloatingMUL(uVar2,*(undefined8 *)(param_2 + 2));
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 4),uVar6);
    uVar7 = CONCAT44(uVar5,uVar5);
    uVar6 = PackedFloatingMUL(uVar6,*(undefined8 *)(param_2 + 6));
    uVar10 = PackedFloatingMUL(*(undefined8 *)(param_2 + 8),uVar4);
    uVar8 = PackedFloatingADD(uVar9,uVar8);
    uVar4 = PackedFloatingMUL(uVar4,*(undefined8 *)(param_2 + 10));
    uVar2 = PackedFloatingADD(uVar6,uVar2);
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 0xc),uVar7);
    uVar8 = PackedFloatingADD(uVar10,uVar8);
    uVar6 = PackedFloatingMUL(uVar7,*(undefined8 *)(param_2 + 0xe));
    uVar4 = PackedFloatingADD(uVar2,uVar4);
    uVar8 = PackedFloatingADD(uVar9,uVar8);
    uVar2 = *(undefined8 *)(param_1 + 4);
    uVar7 = PackedFloatingADD(uVar6,uVar4);
    uVar4 = *(undefined8 *)(param_1 + 6);
    *(undefined8 *)param_3 = uVar8;
    uVar6 = *(undefined8 *)param_2;
    *(undefined8 *)(param_3 + 2) = uVar7;
    uVar3 = (undefined4)((ulonglong)uVar2 >> 0x20);
    uVar5 = (undefined4)((ulonglong)uVar4 >> 0x20);
    uVar1 = (undefined4)uVar2;
    uVar2 = CONCAT44(uVar1,uVar1);
    uVar1 = (undefined4)uVar4;
    uVar4 = CONCAT44(uVar1,uVar1);
    uVar8 = PackedFloatingMUL(uVar6,uVar2);
    uVar6 = CONCAT44(uVar3,uVar3);
    uVar2 = PackedFloatingMUL(uVar2,*(undefined8 *)(param_2 + 2));
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 4),uVar6);
    uVar7 = CONCAT44(uVar5,uVar5);
    uVar6 = PackedFloatingMUL(uVar6,*(undefined8 *)(param_2 + 6));
    uVar10 = PackedFloatingMUL(*(undefined8 *)(param_2 + 8),uVar4);
    uVar8 = PackedFloatingADD(uVar9,uVar8);
    uVar4 = PackedFloatingMUL(uVar4,*(undefined8 *)(param_2 + 10));
    uVar2 = PackedFloatingADD(uVar6,uVar2);
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 0xc),uVar7);
    uVar8 = PackedFloatingADD(uVar10,uVar8);
    uVar6 = PackedFloatingMUL(uVar7,*(undefined8 *)(param_2 + 0xe));
    uVar4 = PackedFloatingADD(uVar2,uVar4);
    uVar8 = PackedFloatingADD(uVar9,uVar8);
    uVar2 = *(undefined8 *)(param_1 + 8);
    uVar7 = PackedFloatingADD(uVar6,uVar4);
    uVar4 = *(undefined8 *)(param_1 + 10);
    *(undefined8 *)(param_3 + 4) = uVar8;
    uVar6 = *(undefined8 *)param_2;
    *(undefined8 *)(param_3 + 6) = uVar7;
    uVar3 = (undefined4)((ulonglong)uVar2 >> 0x20);
    uVar5 = (undefined4)((ulonglong)uVar4 >> 0x20);
    uVar1 = (undefined4)uVar2;
    uVar2 = CONCAT44(uVar1,uVar1);
    uVar1 = (undefined4)uVar4;
    uVar4 = CONCAT44(uVar1,uVar1);
    uVar8 = PackedFloatingMUL(uVar6,uVar2);
    uVar6 = CONCAT44(uVar3,uVar3);
    uVar2 = PackedFloatingMUL(uVar2,*(undefined8 *)(param_2 + 2));
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 4),uVar6);
    uVar7 = CONCAT44(uVar5,uVar5);
    uVar6 = PackedFloatingMUL(uVar6,*(undefined8 *)(param_2 + 6));
    uVar10 = PackedFloatingMUL(*(undefined8 *)(param_2 + 8),uVar4);
    uVar8 = PackedFloatingADD(uVar9,uVar8);
    uVar4 = PackedFloatingMUL(uVar4,*(undefined8 *)(param_2 + 10));
    uVar2 = PackedFloatingADD(uVar6,uVar2);
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 0xc),uVar7);
    uVar8 = PackedFloatingADD(uVar10,uVar8);
    uVar6 = PackedFloatingMUL(uVar7,*(undefined8 *)(param_2 + 0xe));
    uVar4 = PackedFloatingADD(uVar2,uVar4);
    uVar8 = PackedFloatingADD(uVar9,uVar8);
    uVar2 = *(undefined8 *)(param_1 + 0xc);
    uVar7 = PackedFloatingADD(uVar6,uVar4);
    uVar4 = *(undefined8 *)(param_1 + 0xe);
    *(undefined8 *)(param_3 + 8) = uVar8;
    uVar6 = *(undefined8 *)param_2;
    *(undefined8 *)(param_3 + 10) = uVar7;
    uVar3 = (undefined4)((ulonglong)uVar2 >> 0x20);
    uVar5 = (undefined4)((ulonglong)uVar4 >> 0x20);
    uVar1 = (undefined4)uVar2;
    uVar2 = CONCAT44(uVar1,uVar1);
    uVar1 = (undefined4)uVar4;
    uVar4 = CONCAT44(uVar1,uVar1);
    uVar8 = PackedFloatingMUL(uVar6,uVar2);
    uVar6 = CONCAT44(uVar3,uVar3);
    uVar2 = PackedFloatingMUL(uVar2,*(undefined8 *)(param_2 + 2));
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 4),uVar6);
    uVar7 = CONCAT44(uVar5,uVar5);
    uVar6 = PackedFloatingMUL(uVar6,*(undefined8 *)(param_2 + 6));
    uVar10 = PackedFloatingMUL(*(undefined8 *)(param_2 + 8),uVar4);
    uVar8 = PackedFloatingADD(uVar9,uVar8);
    uVar4 = PackedFloatingMUL(uVar4,*(undefined8 *)(param_2 + 10));
    uVar2 = PackedFloatingADD(uVar6,uVar2);
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 0xc),uVar7);
    uVar8 = PackedFloatingADD(uVar10,uVar8);
    uVar6 = PackedFloatingMUL(uVar7,*(undefined8 *)(param_2 + 0xe));
    uVar2 = PackedFloatingADD(uVar2,uVar4);
    uVar4 = PackedFloatingADD(uVar9,uVar8);
    uVar2 = PackedFloatingADD(uVar6,uVar2);
    *(undefined8 *)(param_3 + 0xc) = uVar4;
    *(undefined8 *)(param_3 + 0xe) = uVar2;
    FastExitMediaState();
    return;
  }
  *param_3 = param_1[3] * param_2[0xc] +
             param_1[2] * param_2[8] + param_1[1] * param_2[4] + *param_1 * *param_2;
  param_3[1] = param_1[3] * param_2[0xd] +
               param_1[2] * param_2[9] + param_1[1] * param_2[5] + *param_1 * param_2[1];
  param_3[2] = param_1[3] * param_2[0xe] +
               param_1[2] * param_2[10] + param_1[1] * param_2[6] + *param_1 * param_2[2];
  param_3[3] = param_1[3] * param_2[0xf] +
               param_1[2] * param_2[0xb] + param_1[1] * param_2[7] + *param_1 * param_2[3];
  param_3[4] = param_1[7] * param_2[0xc] +
               param_1[6] * param_2[8] + param_1[5] * param_2[4] + param_1[4] * *param_2;
  param_3[5] = param_1[7] * param_2[0xd] +
               param_1[6] * param_2[9] + param_1[5] * param_2[5] + param_1[4] * param_2[1];
  param_3[6] = param_1[7] * param_2[0xe] +
               param_1[6] * param_2[10] + param_1[5] * param_2[6] + param_1[4] * param_2[2];
  param_3[7] = param_1[7] * param_2[0xf] +
               param_1[6] * param_2[0xb] + param_1[5] * param_2[7] + param_1[4] * param_2[3];
  param_3[8] = param_1[0xb] * param_2[0xc] +
               param_1[10] * param_2[8] + param_1[9] * param_2[4] + param_1[8] * *param_2;
  param_3[9] = param_1[0xb] * param_2[0xd] +
               param_1[10] * param_2[9] + param_1[9] * param_2[5] + param_1[8] * param_2[1];
  param_3[10] = param_1[0xb] * param_2[0xe] +
                param_1[10] * param_2[10] + param_1[9] * param_2[6] + param_1[8] * param_2[2];
  param_3[0xb] = param_1[0xb] * param_2[0xf] +
                 param_1[10] * param_2[0xb] + param_1[9] * param_2[7] + param_1[8] * param_2[3];
  param_3[0xc] = param_1[0xf] * param_2[0xc] +
                 param_1[0xe] * param_2[8] + param_1[0xd] * param_2[4] + param_1[0xc] * *param_2;
  param_3[0xd] = param_1[0xf] * param_2[0xd] +
                 param_1[0xe] * param_2[9] + param_1[0xd] * param_2[5] + param_1[0xc] * param_2[1];
  param_3[0xe] = param_1[0xf] * param_2[0xe] +
                 param_1[0xe] * param_2[10] + param_1[0xd] * param_2[6] + param_1[0xc] * param_2[2];
  param_3[0xf] = param_1[0xf] * param_2[0xf] +
                 param_1[0xe] * param_2[0xb] + param_1[0xd] * param_2[7] + param_1[0xc] * param_2[3]
  ;
  return;
}

