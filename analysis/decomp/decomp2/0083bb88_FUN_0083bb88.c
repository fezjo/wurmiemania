// 0083bb88 FUN_0083bb88 size=166

void FUN_0083bb88(int *param_1,int param_2)

{
  int iVar1;
  
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  if (DAT_0083bc34 == (DAT_0083bc30 & *(ushort *)(param_1 + 7))) {
    iVar1 = param_1[0x1d];
    if ((*(int *)(iVar1 + 0xc) == 0) || (param_1[0x12] <= *(int *)(iVar1 + 0xc))) {
      if ((*(int *)(iVar1 + 0x14) != 0) && (param_1[0x12] < *(int *)(iVar1 + 0x14))) {
        *(int *)(iVar1 + 0x14) = param_1[0x12];
      }
    }
    else {
      *(int *)(iVar1 + 0xc) = param_1[0x12];
    }
    if ((*(int *)(iVar1 + 8) == 0) || (param_1[0x13] <= *(int *)(iVar1 + 8))) {
      if ((*(int *)(iVar1 + 0x10) != 0) && (param_1[0x13] < *(int *)(iVar1 + 0x10))) {
        *(int *)(iVar1 + 0x10) = param_1[0x13];
      }
    }
    else {
      *(int *)(iVar1 + 8) = param_1[0x13];
    }
    iVar1 = *(int *)(param_2 + 8);
    if ((((iVar1 != 0) && (param_1[0x28] != 0)) && ((*(byte *)((int)param_1 + 0x55) & 4) == 0)) &&
       ((((*(byte *)(iVar1 + 0x18) & 1) == 0 && (*(int *)(iVar1 + 0x10) != 0)) &&
        (*(int *)(iVar1 + 0x14) != 0)))) {
      FUN_0083b288(param_1);
    }
  }
  return;
}

