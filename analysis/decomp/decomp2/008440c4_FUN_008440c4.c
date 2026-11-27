// 008440c4 FUN_008440c4 size=220

void FUN_008440c4(int param_1,char param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int *piVar3;
  int *piVar4;
  byte bVar5;
  int aiStack_17f8 [1531];
  
  bVar5 = 0;
  if (((*(byte *)(*(int *)(param_1 + 0x14) + 0x1c) & 1) == 0) && (*(int *)(param_1 + 100) != 0)) {
    iVar1 = FUN_0083f3b8(*(int *)(param_1 + 0x14));
    if (0 < iVar1) {
      (**(code **)(**(int **)(param_1 + 0x14) + 0x44))
                (*(int **)(param_1 + 0x14),aiStack_17f8 + 0x5f7);
      (**(code **)(**(int **)(param_1 + 0x14) + 0x8c))
                (*(int **)(param_1 + 0x14),aiStack_17f8 + 0x5f7);
      if ((param_2 != '\0') ||
         (uVar2 = FUN_00808960(aiStack_17f8 + 0x5f7,(int *)(param_1 + 0x1d),0x10),
         (char)uVar2 == '\0')) {
        piVar3 = (int *)(param_1 + 0x21 + (uint)bVar5 * -8);
        *(int *)(param_1 + 0x1d) = aiStack_17f8[0x5f7];
        piVar4 = piVar3 + (uint)bVar5 * -2 + 1;
        *piVar3 = aiStack_17f8[(uint)bVar5 * -2 + 0x5f8];
        *piVar4 = aiStack_17f8[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
        piVar4[(uint)bVar5 * -2 + 1] =
             (aiStack_17f8 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
        iVar1 = *(int *)(param_1 + 100);
        if (*(char *)(iVar1 + 0x10) == '\x01') {
          FUN_00842af8(iVar1,aiStack_17f8[0x5f9] - aiStack_17f8[0x5f7]);
          *(int *)(param_1 + 0x68) = aiStack_17f8[0x5fa] - aiStack_17f8[0x5f8];
        }
        else if (*(char *)(iVar1 + 0x10) == '\x02') {
          FUN_00842af8(iVar1,aiStack_17f8[0x5fa] - aiStack_17f8[0x5f8]);
          *(int *)(param_1 + 0x68) = aiStack_17f8[0x5f9] - aiStack_17f8[0x5f7];
        }
        iVar1 = FUN_0083f324(*(int *)(param_1 + 0x14));
        if ((0 < iVar1) && (FUN_008444e0(param_1,0,extraout_ECX), *(int *)(param_1 + 0x6c) == 0)) {
          FUN_00842e84(param_1,0,extraout_ECX_00);
        }
      }
    }
  }
  return;
}

