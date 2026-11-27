// 0087d4e4 FUN_0087d4e4 size=145

void FUN_0087d4e4(int *param_1,float *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  float afStack_84 [6];
  float local_6c [4];
  float afStack_5c [16];
  float afStack_1c [3];
  
  (**(code **)(*param_1 + 0x4c))(param_1,local_6c);
  FUN_0086fd0c(param_2,local_6c);
  if ((param_1[0x18] != 0) && (iVar3 = *(int *)(param_1[0x18] + 0xc), -1 < iVar3 + -1)) {
    iVar2 = 0;
    do {
      piVar1 = *(int **)(*(int *)(param_1[0x18] + 8) + iVar2 * 4);
      FUN_0087d578(piVar1,afStack_84);
      FUN_0087ea58((int)piVar1,afStack_5c);
      FUN_0086fd4c(afStack_84,afStack_5c);
      FUN_0086fca4(param_2,afStack_84);
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_0086cdac(param_1[0x14],afStack_1c);
  FUN_0086fee8(param_2,afStack_1c);
  return;
}

