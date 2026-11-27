// 008394f8 FUN_008394f8 size=145

void FUN_008394f8(int *param_1,int *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint uVar3;
  
  *(ushort *)(param_1 + 0x15) = *(ushort *)(param_1 + 0x15) | 8;
  piVar1 = (int *)param_2[0xb];
  uVar2 = FUN_00803d10(piVar1,(int)PTR_LAB_008364a4);
  uVar3 = extraout_ECX;
  if ((char)uVar2 != '\0') {
    (**(code **)(*param_1 + 0x68))(param_1,piVar1);
    uVar3 = extraout_ECX_00;
  }
  FUN_00821eec(param_1,param_2,uVar3);
  *(ushort *)(param_1 + 0x15) = *(ushort *)(param_1 + 0x15) & 0xfff7;
  if (param_1[0xc] != 0) {
    FUN_0083b254((int)param_1,0xb009,0,0);
    FUN_0083b254((int)param_1,0xb008,0,0);
    FUN_0083b254((int)param_1,0xb023,0,0);
    FUN_0083b254((int)param_1,0xb035,0,0);
    FUN_0083b254((int)param_1,0xb03d,0,0);
  }
  return;
}

