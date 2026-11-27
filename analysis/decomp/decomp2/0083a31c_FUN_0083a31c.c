// 0083a31c FUN_0083a31c size=126

void FUN_0083a31c(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if (param_1[0xc] != 0) {
    iVar2 = FUN_00819390(*(int *)(param_1[0xc] + 0x198),(int)param_1);
    if (-1 < iVar2) {
      iVar1 = (*(int **)(param_1[0xc] + 0x198))[2];
      if (param_2 < 0) {
        param_2 = 0;
      }
      if (iVar1 <= param_2) {
        param_2 = iVar1 + -1;
      }
      if (iVar2 != param_2) {
        FUN_008191d4(*(int **)(param_1[0xc] + 0x198),iVar2);
        FUN_008193b0(*(int **)(param_1[0xc] + 0x198),param_2,(int)param_1);
        FUN_0083a4f4((int)param_1,*(char *)((int)param_1 + 0x57),'\x01');
        piVar3 = (int *)FUN_00850a10(param_1);
        if ((*(byte *)(piVar3 + 0x15) & 4) != 0) {
          FUN_00803d80(piVar3,CONCAT31((int3)((uint)extraout_EDX >> 8),1),extraout_ECX);
        }
      }
    }
  }
  return;
}

