// 00860638 FUN_00860638 size=28

undefined4 FUN_00860638(int *param_1,int *param_2)

{
  if (((*param_2 == *param_1) && (param_2[1] == param_1[1])) && (param_2[2] == param_1[2])) {
    return CONCAT31((int3)((uint)param_1 >> 8),1);
  }
  return 0;
}

