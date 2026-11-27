// 0080183c FUN_0080183c size=142

void FUN_0080183c(int param_1,int *param_2)

{
  int *piVar1;
  uint uVar2;
  int local_18 [2];
  
  uVar2 = param_1 + 0x3fffU & 0xffffc000;
  do {
    for (piVar1 = DAT_008c55f8; (int **)piVar1 != &DAT_008c55f8; piVar1 = (int *)*piVar1) {
      if ((int)uVar2 <= piVar1[3]) {
        FUN_00801728(piVar1[2],uVar2,param_2);
        if (*param_2 == 0) {
          return;
        }
        piVar1[2] = piVar1[2] + param_2[1];
        piVar1[3] = piVar1[3] - param_2[1];
        if (piVar1[3] == 0) {
          FUN_00801478(piVar1);
          return;
        }
        return;
      }
    }
    FUN_00801594(uVar2,param_2);
    if (*param_2 == 0) {
      return;
    }
    FUN_00801490((int *)&DAT_008c55f8,param_2,local_18);
  } while (local_18[0] != 0);
  FUN_00801670((LPVOID)*param_2,param_2[1],local_18);
  *param_2 = 0;
  return;
}

