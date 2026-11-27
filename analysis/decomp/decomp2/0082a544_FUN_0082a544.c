// 0082a544 FUN_0082a544 size=153

void FUN_0082a544(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_20;
  
  iVar1 = param_1[10];
  if (((*(int *)(iVar1 + 8) == 0) && (*(int *)(iVar1 + 0x14) == 0)) && (*(int *)(iVar1 + 0x6c) != 0)
     ) {
    uStackY_20 = 0x82a571;
    FUN_0081b86c(*(int **)(iVar1 + 0x6c),param_2,param_3,0,0);
    iVar1 = param_1[4];
    iVar2 = param_1[5];
    uStackY_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStackY_20;
    param_1[4] = 0;
    param_1[5] = 0;
    (**(code **)(*param_1 + 0x54))(param_1,*(undefined4 *)(param_1[10] + 0x6c));
    *in_FS_OFFSET = uStackY_20;
    param_1[4] = iVar1;
    param_1[5] = iVar2;
    return;
  }
  iVar1 = param_1[10];
  if (*(int *)(iVar1 + 8) == 0) {
    *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(iVar1 + 0x14);
  }
  return;
}

