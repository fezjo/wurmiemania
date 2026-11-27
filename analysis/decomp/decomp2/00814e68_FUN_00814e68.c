// 00814e68 FUN_00814e68 size=56

void FUN_00814e68(int param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  int *local_10;
  
  local_10 = param_3;
  iVar1 = FUN_00815094(CONCAT22((short)((uint)param_1 >> 0x10),(short)*param_3),&local_10);
  if ((char)iVar1 == '\0') {
    FUN_00815014();
  }
  else {
    (**(code **)(*local_10 + 0x1c))(local_10,param_2,param_3,*(undefined2 *)(param_1 + 4));
  }
  return;
}

