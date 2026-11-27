// 00865a54 FUN_00865a54 size=92

undefined1 FUN_00865a54(char *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = FUN_00804f38(param_1,*(char **)(param_4 + -4));
  uVar1 = 0;
  if (0 < iVar2) {
    iVar3 = FUN_00804bf4((int)param_1);
    iVar4 = FUN_00804bf4(*(int *)(param_4 + -4));
    if ((iVar3 + iVar2 + -1 != iVar4) &&
       (iVar3 = FUN_00804bf4((int)param_1),
       *(char *)(*(int *)(param_4 + -4) + -1 + iVar2 + iVar3) != ' ')) {
      return 0;
    }
    uVar1 = 1;
  }
  return uVar1;
}

