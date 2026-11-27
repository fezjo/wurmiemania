// 00815924 FUN_00815924 size=62

void FUN_00815924(int *param_1,int param_2,int *param_3)

{
  code *pcVar1;
  int *piVar2;
  
  piVar2 = *(int **)(param_2 + 0x10);
  if (*(int **)(param_2 + 0x10) == (int *)0x80000000) {
    piVar2 = param_3;
  }
  pcVar1 = *(code **)(param_2 + 4);
  if (*(byte *)(param_2 + 7) == 0xff) {
    FUN_00815910(param_3,*(undefined4 **)(((uint)pcVar1 & 0xffffff) + (int)param_1));
    return;
  }
  if (*(byte *)(param_2 + 7) < 0xfe) {
    (*pcVar1)(param_1,piVar2);
    return;
  }
  (**(code **)((int)(short)pcVar1 + *param_1))();
  return;
}

