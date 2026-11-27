// 00844754 FUN_00844754 size=144

void FUN_00844754(int param_1,undefined4 param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int extraout_ECX;
  int extraout_ECX_00;
  
  if ((param_1 != *(int *)(param_4 + -4)) &&
     (*(char *)(*(int *)(param_1 + 0x14) + 0x10) ==
      *(char *)(*(int *)(*(int *)(param_4 + -4) + 0x14) + 0x10))) {
    iVar1 = FUN_00842ad0(param_1);
    iVar2 = FUN_00842ad0(*(int *)(param_4 + -4));
    param_3 = extraout_ECX;
    if ((iVar2 < iVar1) &&
       ((*(int *)(param_1 + 4) == 0 ||
        ((*(int *)(param_1 + 4) != 0 && (*(char *)(*(int *)(param_1 + 4) + 0x57) != '\0')))))) {
      iVar1 = FUN_00842ad0(param_1);
      iVar1 = FUN_0082c218(*(int *)(param_4 + -8),iVar1);
      *(int *)(param_4 + -8) = iVar1;
      param_3 = extraout_ECX_00;
    }
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    iVar1 = param_4;
    FUN_00844754(*(int *)(param_1 + 0xc),param_4,param_3,param_4);
    param_3 = iVar1;
  }
  if (*(int *)(param_1 + 8) != 0) {
    FUN_00844754(*(int *)(param_1 + 8),param_4,param_3,param_4);
  }
  return;
}

