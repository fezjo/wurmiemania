// 008805f0 FUN_008805f0 size=41

void FUN_008805f0(int param_1,undefined4 *param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x90);
  if (piVar1 == (int *)0x0) {
    FUN_0087d4c8(param_1,param_2);
  }
  else {
    (**(code **)(*piVar1 + 0x4c))(piVar1,param_2);
  }
  return;
}

