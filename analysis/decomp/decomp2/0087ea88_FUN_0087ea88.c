// 0087ea88 FUN_0087ea88 size=156

void FUN_0087ea88(int *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *puVar3;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float fVar4;
  float fVar5;
  float afStack_1c [4];
  
  puVar1 = (undefined4 *)param_1[0xe];
  puVar3 = puVar1;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *param_2;
    param_2 = param_2 + 1;
    puVar3 = puVar3 + 1;
  }
  FUN_00860434((float *)(puVar1 + 8),afStack_1c);
  FUN_0086ccd4(param_1[0x12],afStack_1c);
  FUN_00860434((float *)(param_1[0xe] + 0x10),afStack_1c);
  FUN_0086ccd4(param_1[0x13],afStack_1c);
  FUN_008601f4();
  fVar5 = (float)in_ST0;
  FUN_008601f4();
  fVar4 = (float)in_ST1;
  FUN_008601f4();
  FUN_0086cc44((int *)param_1[0x14],extraout_EDX,extraout_ECX,0,(float)in_ST2,fVar4,fVar5);
  FUN_0086ccd4(param_1[0x11],(undefined4 *)(param_1[0xe] + 0x30));
  FUN_0087e008(param_1);
  return;
}

