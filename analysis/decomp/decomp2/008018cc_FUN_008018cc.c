// 008018cc FUN_008018cc size=291

void FUN_008018cc(LPVOID param_1,int param_2,int *param_3)

{
  int *piVar1;
  uint uVar2;
  LPVOID local_20;
  int local_1c;
  int local_18 [2];
  
  uVar2 = param_2 + 0x3fffU & 0xffffc000;
LAB_008018eb:
  do {
    for (piVar1 = DAT_008c55f8; ((int **)piVar1 != &DAT_008c55f8 && (param_1 != (LPVOID)piVar1[2]));
        piVar1 = (int *)*piVar1) {
    }
    if (param_1 == (LPVOID)piVar1[2]) {
      if ((int)uVar2 <= piVar1[3]) goto LAB_0080199f;
      FUN_008015f8((LPVOID)(piVar1[2] + piVar1[3]),uVar2 - piVar1[3],(int *)&local_20);
      if (local_20 != (LPVOID)0x0) {
        FUN_00801490((int *)&DAT_008c55f8,(int *)&local_20,local_18);
        if (local_18[0] == 0) {
          FUN_00801670(local_20,local_1c,local_18);
          *param_3 = 0;
          return;
        }
        goto LAB_008018eb;
      }
    }
    FUN_008015f8(param_1,uVar2,(int *)&local_20);
    if (local_20 == (LPVOID)0x0) {
LAB_0080199f:
      if ((param_1 != (LPVOID)piVar1[2]) || (piVar1[3] < (int)uVar2)) {
        *param_3 = 0;
        return;
      }
      FUN_00801728((uint)piVar1[2],uVar2,param_3);
      if (*param_3 == 0) {
        return;
      }
      piVar1[2] = piVar1[2] + param_3[1];
      piVar1[3] = piVar1[3] - param_3[1];
      if (piVar1[3] == 0) {
        FUN_00801478(piVar1);
        return;
      }
      return;
    }
    FUN_00801490((int *)&DAT_008c55f8,(int *)&local_20,local_18);
    if (local_18[0] == 0) {
      FUN_00801670(local_20,local_1c,local_18);
      *param_3 = 0;
      return;
    }
  } while( true );
}

