// 00880d88 FUN_00880d88 size=102

void FUN_00880d88(int param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 0x44) == 0) {
    piVar1 = FUN_00868be4((int *)PTR_PTR_00867fd4,'\x01',param_3);
    *(int **)(param_1 + 0x44) = piVar1;
  }
  iVar2 = FUN_00868d28(*(int *)(param_1 + 0x44),param_2);
  if (iVar2 < 0) {
    FUN_00868c54(*(int *)(param_1 + 0x44),param_2);
    if (*(int *)(param_1 + 0x3c) == 0) {
      iVar2 = FUN_00868d20(*(int *)(param_1 + 0x44),0);
      *(undefined4 *)(param_1 + 0x3c) = *(undefined4 *)(iVar2 + 0x20);
    }
    if ((1 < *(int *)(*(int *)(param_1 + 0x44) + 0xc)) && (*(int *)(param_1 + 0x3c) != 0)) {
      FUN_0086df14(*(int **)(param_1 + 0x3c),*(int *)(param_2 + 0x20));
    }
  }
  return;
}

