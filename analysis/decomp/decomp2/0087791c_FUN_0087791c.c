// 0087791c FUN_0087791c size=31

undefined4 FUN_0087791c(int param_1)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 0x28) == 0) {
    piVar1 = FUN_00877474((int *)PTR_PTR_0087333c,'\x01',param_1);
    *(int **)(param_1 + 0x28) = piVar1;
  }
  return *(undefined4 *)(param_1 + 0x28);
}

