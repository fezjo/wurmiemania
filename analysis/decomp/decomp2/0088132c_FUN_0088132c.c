// 0088132c FUN_0088132c size=244

undefined4 FUN_0088132c(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar4;
  undefined4 *extraout_EDX;
  undefined4 *extraout_EDX_00;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  byte bVar9;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  int local_10;
  
  bVar9 = 0;
  iVar2 = FUN_0087d104(param_1);
  if (-1 < iVar2 + -1) {
    local_10 = 0;
    do {
      piVar3 = (int *)FUN_0087d0e4(param_1,local_10);
      if ((char)piVar3[0x19] != '\0') {
        cVar1 = (**(code **)(*piVar3 + 0x54))
                          (piVar3,*(undefined4 *)(param_4 + -0x14),*(undefined4 *)(param_4 + -0x18),
                           *(undefined4 *)(param_4 + -0x1c),param_4 + -0x10);
        uVar4 = extraout_ECX;
        puVar5 = extraout_EDX;
        if (cVar1 != '\0') {
          FUN_008606e8();
          puVar6 = (undefined4 *)(float)in_ST0;
          uVar4 = extraout_ECX_00;
          puVar5 = extraout_EDX_00;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          if ((float)puVar6 < *(float *)(param_4 + -0x20)) {
            *(int **)(param_4 + -0x24) = piVar3;
            *(undefined4 **)(param_4 + -0x20) = puVar6;
            puVar5 = puVar6;
            if (*(int *)(param_4 + 0xc) != 0) {
              puVar5 = *(undefined4 **)(param_4 + 0xc);
              puVar8 = puVar5 + (uint)bVar9 * -2 + 1;
              puVar6 = (undefined4 *)(param_4 + -0xc + (uint)bVar9 * -8);
              *puVar5 = *(undefined4 *)(param_4 + -0x10);
              puVar7 = puVar6 + (uint)bVar9 * -2 + 1;
              *puVar8 = *puVar6;
              puVar8[(uint)bVar9 * -2 + 1] = *puVar7;
              (puVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] = puVar7[(uint)bVar9 * -2 + 1];
            }
            if (*(int *)(param_4 + 8) != 0) {
              puVar5 = *(undefined4 **)(param_4 + 8);
              puVar8 = puVar5 + (uint)bVar9 * -2 + 1;
              puVar6 = (undefined4 *)(param_4 + -0x30 + (uint)bVar9 * -8);
              *puVar5 = *(undefined4 *)(param_4 + -0x34);
              puVar7 = puVar6 + (uint)bVar9 * -2 + 1;
              *puVar8 = *puVar6;
              puVar8[(uint)bVar9 * -2 + 1] = *puVar7;
              (puVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] = puVar7[(uint)bVar9 * -2 + 1];
            }
          }
        }
        FUN_0088132c((int)piVar3,puVar5,uVar4,param_4);
      }
      local_10 = local_10 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return 0;
}

