// 00860d1c FUN_00860d1c size=250

void FUN_00860d1c(float *param_1,float *param_2,float *param_3)

{
  undefined4 uVar1;
  undefined4 uVar3;
  undefined8 uVar2;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  
  if (DAT_008c33d0 == '\x01') {
    uVar3 = (undefined4)((ulonglong)*(undefined8 *)param_1 >> 0x20);
    uVar1 = (undefined4)*(undefined8 *)param_1;
    uVar2 = CONCAT44(uVar1,uVar1);
    uVar7 = PackedFloatingMUL(*(undefined8 *)param_2,uVar2);
    uVar5 = CONCAT44(uVar3,uVar3);
    uVar3 = (undefined4)((ulonglong)*(undefined8 *)(param_1 + 2) >> 0x20);
    uVar8 = PackedFloatingMUL(*(undefined8 *)(param_2 + 4),uVar5);
    uVar1 = (undefined4)*(undefined8 *)(param_1 + 2);
    uVar4 = CONCAT44(uVar1,uVar1);
    uVar2 = PackedFloatingMUL(uVar2,*(undefined8 *)(param_2 + 2));
    uVar6 = CONCAT44(uVar3,uVar3);
    uVar5 = PackedFloatingMUL(uVar5,*(undefined8 *)(param_2 + 6));
    uVar9 = PackedFloatingMUL(*(undefined8 *)(param_2 + 8),uVar4);
    uVar7 = PackedFloatingADD(uVar8,uVar7);
    uVar4 = PackedFloatingMUL(uVar4,*(undefined8 *)(param_2 + 10));
    uVar2 = PackedFloatingADD(uVar5,uVar2);
    uVar8 = PackedFloatingMUL(*(undefined8 *)(param_2 + 0xc),uVar6);
    uVar7 = PackedFloatingADD(uVar9,uVar7);
    uVar5 = PackedFloatingMUL(uVar6,*(undefined8 *)(param_2 + 0xe));
    uVar2 = PackedFloatingADD(uVar2,uVar4);
    uVar4 = PackedFloatingADD(uVar8,uVar7);
    uVar2 = PackedFloatingADD(uVar5,uVar2);
    *(undefined8 *)param_3 = uVar4;
    *(undefined8 *)(param_3 + 2) = uVar2;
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
  return;
}

