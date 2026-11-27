// 00851278 FUN_00851278 size=193

void FUN_00851278(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  if ((*(byte *)(*(int *)(param_1 + 4) + 0x1c) & 2) == 0) {
    if (*(int *)(param_1 + 0x14) < param_2) {
      param_2 = *(int *)(param_1 + 0x14);
    }
    else if (param_2 < 0) {
      param_2 = 0;
    }
    iVar2 = *(int *)(param_1 + 0xc);
    if (param_2 != iVar2) {
      *(int *)(param_1 + 0xc) = param_2;
      if (*(char *)(param_1 + 0x18) == '\0') {
        FUN_00840440(*(int **)(param_1 + 4),iVar2 - param_2,0);
      }
      else {
        FUN_00840440(*(int **)(param_1 + 4),0,iVar2 - param_2);
      }
      if ((((*(byte *)(*(int **)(param_1 + 4) + 7) & 0x10) != 0) &&
          (piVar1 = FUN_008509e8(*(int **)(param_1 + 4)), piVar1 != (int *)0x0)) &&
         (piVar1[0x94] != 0)) {
        (**(code **)(*(int *)piVar1[0x94] + 0xc))();
      }
    }
    FUN_00840888(*(int **)(param_1 + 4));
    iVar2 = (**(code **)PTR_DAT_008c3d60)();
    if (iVar2 != *(int *)(param_1 + 0xc)) {
      FUN_00840888(*(int **)(param_1 + 4));
      (**(code **)PTR_DAT_008c40b0)();
    }
  }
  else {
    *(int *)(param_1 + 0xc) = param_2;
  }
  return;
}

