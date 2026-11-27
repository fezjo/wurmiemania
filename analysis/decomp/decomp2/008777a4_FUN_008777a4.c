// 008777a4 FUN_008777a4 size=31

undefined4 FUN_008777a4(int param_1)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 0x24) == 0) {
    piVar1 = FUN_00875b44((int *)PTR_PTR_00872e94,'\x01',param_1);
    *(int **)(param_1 + 0x24) = piVar1;
  }
  return *(undefined4 *)(param_1 + 0x24);
}

