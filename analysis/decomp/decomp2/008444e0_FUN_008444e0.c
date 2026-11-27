// 008444e0 FUN_008444e0 size=43

void FUN_008444e0(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 *puVar2;
  undefined1 local_8 [4];
  
  puVar2 = local_8 + 4;
  if (param_2 == 0) {
    param_2 = *(int *)(*(int *)(param_1 + 100) + 8);
  }
  FUN_00844458(param_2,param_2,param_3,(int)(local_8 + 4));
  iVar1 = **(int **)(param_1 + 0x14);
  (**(code **)(iVar1 + 0x7c))(*(int **)(param_1 + 0x14),iVar1,puVar2);
  return;
}

