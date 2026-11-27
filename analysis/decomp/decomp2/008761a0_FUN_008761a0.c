// 008761a0 FUN_008761a0 size=39

undefined4 FUN_008761a0(int param_1)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 0x3c) == 0) {
    piVar1 = FUN_0086c9cc((int *)PTR_LAB_0086c504,'\x01',param_1,1,(undefined4 *)PTR_DAT_008c3d50);
    *(int **)(param_1 + 0x3c) = piVar1;
  }
  return *(undefined4 *)(param_1 + 0x3c);
}

