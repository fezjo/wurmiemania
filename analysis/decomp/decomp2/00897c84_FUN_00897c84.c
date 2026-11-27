// 00897c84 FUN_00897c84 size=533

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00897c84(uint param_1,int param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (param_2 == 1) {
    if (0xc < param_1) {
      param_1 = thunk_FUN_00802898(param_1);
    }
    *(undefined1 *)((&DAT_00905370)[param_1] + 0x59) = 1;
    *(double *)(*(int *)(param_4 + -0xc) + 0x68) =
         (double)((float)*(double *)(*(int *)(param_4 + -0xc) + 0x68) -
                 _DAT_00897e9c * (float)*(double *)(param_4 + 8));
    if (*(double *)(*(int *)(param_4 + -0xc) + 0x68) < (double)_DAT_00897ea0) {
      iVar1 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x68) = 0;
      *(undefined4 *)(iVar1 + 0x6c) = 0x3ff00000;
    }
  }
  else if (param_2 == 4) {
    if (0xc < param_1) {
      param_1 = thunk_FUN_00802898(param_1);
    }
    *(undefined1 *)((&DAT_00905370)[param_1] + 0x59) = 1;
    *(double *)(*(int *)(param_4 + -0xc) + 0x68) =
         (double)((float)*(double *)(*(int *)(param_4 + -0xc) + 0x68) -
                 _DAT_00897e9c * (float)*(double *)(param_4 + 8));
    if (*(double *)(*(int *)(param_4 + -0xc) + 0x68) < (double)_DAT_00897ea0) {
      iVar1 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x68) = 0;
      *(undefined4 *)(iVar1 + 0x6c) = 0x3ff00000;
    }
  }
  else if (param_2 == 5) {
    if (0xc < param_1) {
      param_1 = thunk_FUN_00802898(param_1);
    }
    *(undefined1 *)((&DAT_00905370)[param_1] + 0x59) = 1;
    *(double *)(*(int *)(param_4 + -0xc) + 0x68) =
         *(double *)(*(int *)(param_4 + -0xc) + 0x68) - (double)_DAT_00897ea4;
    if ((double)_DAT_00897ea0 <= *(double *)(*(int *)(param_4 + -0xc) + 0x68)) {
      *(undefined4 *)(param_4 + -0x18) = *(undefined4 *)(*(int *)(param_4 + -0xc) + 0x18);
      *(undefined4 *)(param_4 + -0x14) = *(undefined4 *)(*(int *)(param_4 + -0xc) + 0x1c);
      iVar1 = *(int *)(param_4 + -0xc);
      iVar2 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(iVar2 + 0x40);
      *(undefined4 *)(iVar1 + 0x1c) = *(undefined4 *)(iVar2 + 0x44);
      iVar1 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(param_4 + -0x18);
      *(undefined4 *)(iVar1 + 0x44) = *(undefined4 *)(param_4 + -0x14);
      *(undefined4 *)(param_4 + -0x18) = *(undefined4 *)(*(int *)(param_4 + -0xc) + 8);
      *(undefined4 *)(param_4 + -0x14) = *(undefined4 *)(*(int *)(param_4 + -0xc) + 0xc);
      iVar1 = *(int *)(param_4 + -0xc);
      iVar2 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(iVar2 + 0x20);
      *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(iVar2 + 0x24);
      iVar1 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x20) = *(undefined4 *)(param_4 + -0x18);
      *(undefined4 *)(iVar1 + 0x24) = *(undefined4 *)(param_4 + -0x14);
      *(undefined4 *)(param_4 + -0x18) = *(undefined4 *)(*(int *)(param_4 + -0xc) + 0x10);
      *(undefined4 *)(param_4 + -0x14) = *(undefined4 *)(*(int *)(param_4 + -0xc) + 0x14);
      iVar1 = *(int *)(param_4 + -0xc);
      iVar2 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(iVar2 + 0x28);
      *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(iVar2 + 0x2c);
      iVar1 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x28) = *(undefined4 *)(param_4 + -0x18);
      *(undefined4 *)(iVar1 + 0x2c) = *(undefined4 *)(param_4 + -0x14);
    }
    else {
      iVar1 = *(int *)(param_4 + -0xc);
      *(undefined4 *)(iVar1 + 0x68) = 0;
      *(undefined4 *)(iVar1 + 0x6c) = 0x3ff00000;
    }
  }
  return;
}

