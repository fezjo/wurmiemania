// 0087d578 FUN_0087d578 size=117

void FUN_0087d578(int *param_1,float *param_2)

{
  int iVar1;
  int iVar2;
  float afStack_78 [6];
  float local_60 [4];
  float afStack_50 [16];
  
  (**(code **)(*param_1 + 0x4c))(param_1,local_60);
  FUN_0086fd0c(param_2,local_60);
  if ((param_1[0x18] != 0) && (iVar2 = *(int *)(param_1[0x18] + 0xc), -1 < iVar2 + -1)) {
    iVar1 = 0;
    do {
      FUN_0087d578(*(int **)(*(int *)(param_1[0x18] + 8) + iVar1 * 4),afStack_78);
      FUN_0087ea58(*(int *)(*(int *)(param_1[0x18] + 8) + iVar1 * 4),afStack_50);
      FUN_0086fd4c(afStack_78,afStack_50);
      FUN_0086fca4(param_2,afStack_78);
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

