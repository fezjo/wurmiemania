// 0083dadc FUN_0083dadc size=20

undefined4 FUN_0083dadc(int *param_1,int *param_2)

{
  if ((*param_1 == *param_2) && (param_1[1] == param_2[1])) {
    return CONCAT31((int3)((uint)param_1[1] >> 8),1);
  }
  return 0;
}

